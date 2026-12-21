#include <iostream>
#include <vector>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <string>
#include <algorithm>
#include <stdexcept>
#include <locale.h>
#include <cstdlib>

using namespace std;

// Математические и физические константы
const double PI = 3.14159265358979323846;
const double G = 9.81;

// Исходные данные самолета Ил-76 и силовой установки (Вариант 9)
const double IL76_MASS_0 = 170000.0;     // Начальная взлетная масса, кг
const double IL76_MIN_MASS = 92000.0;      // Минимальная посадочная/пустая масса, кг
const double IL76_WING_AREA = 300.0;        // Площадь крыла S, м^2
const int    IL76_ENG_COUNT = 4;            // Число двигателей Д-30КП
const double D30KP_P_NOM = 9500.0;       // Номинальная тяга 1 двигателя на стенде, кгс
const double THRUST_MODE_PCT = 0.90;         // Максимальный режим по варианту (90% от ном.)
const double PHI_ENG = 0.0;          // Угол установки двигателей, рад

// Граничные условия траектории (Вариант 9)
const double H_START = 400.0;                // Начальная высота, м
const double H_END = 6500.0;               // Конечная высота, м
const double V_START = 320.0 / 3.6;          // Начальная скорость, м/с (320 км/ч)
const double V_END = 800.0 / 3.6;          // Конечная скорость, м/с (800 км/ч)

// Ограничения летной эксплуатации Ил-76 (по графикам методички)
const double M_MAX_LIMIT = 0.80;            // Максимально допустимое число Маха
const double CY_MAX_CLEAN = 1.38;            // Критический коэффициент подъемной силы
const double THETA_MAX = 25.0 * PI / 180.0; // Максимальный угол наклона траектории, рад

// Класс для записи табличных данных в формат CSV
class CSVWriter {
private:
    ofstream fout;
public:
    CSVWriter(const string& fn) {
        fout.open(fn);
        if (!fout.is_open()) {
            throw runtime_error("Не удалось открыть файл для записи: " + fn);
        }
    }

    ~CSVWriter() {
        if (fout.is_open()) fout.close();
    }

    void writeHeader(const vector<string>& cols) {
        for (size_t i = 0; i < cols.size(); ++i) {
            fout << cols[i];
            if (i + 1 < cols.size()) fout << ",";
        }
        fout << "\n";
    }

    void writeRow(const vector<double>& vals) {
        fout << fixed << setprecision(4);
        for (size_t i = 0; i < vals.size(); ++i) {
            fout << vals[i];
            if (i + 1 < vals.size()) fout << ",";
        }
        fout << "\n";
    }
};

// Класс стандартной атмосферы по ГОСТ 4401-81
class Atmosphere {
private:
    vector<double> h_tab;
    vector<double> t_tab;
    vector<double> p_tab;
    vector<double> rho_tab;
    vector<double> a_tab;

    double interp1D(double x, const vector<double>& vx, const vector<double>& vy) const {
        if (x <= vx.front()) return vy.front();
        if (x >= vx.back())  return vy.back();
        for (size_t i = 0; i + 1 < vx.size(); ++i) {
            if (x >= vx[i] && x <= vx[i + 1]) {
                double k = (x - vx[i]) / (vx[i + 1] - vx[i]);
                return vy[i] + k * (vy[i + 1] - vy[i]);
            }
        }
        return vy.back();
    }

public:
    Atmosphere() {
        h_tab = { 0, 500, 1000, 2000, 3000, 4000, 5000, 6000, 7000, 8000, 9000, 10000, 11000 };
        t_tab = { 288.15, 284.90, 281.651, 275.154, 268.659, 262.166, 255.676,
                   249.187, 242.70, 236.215, 229.733, 223.252, 216.650 };
        p_tab = { 101325.0, 95461.3, 89876.3, 79501.4, 70121.2, 61660.4, 54048.3,
                   47217.6, 41105.1, 35651.6, 30800.7, 26499.9, 22632.0 };
        rho_tab = { 1.22500, 1.16727, 1.11166, 1.00655, 0.909254, 0.819347, 0.736429,
                   0.660111, 0.590018, 0.526783, 0.467063, 0.413510, 0.363918 };
        a_tab = { 340.294, 338.370, 336.435, 332.532, 328.584, 324.589, 320.545,
                   316.452, 312.306, 308.105, 303.848, 299.532, 295.069 };
    }

    double getTemperature(double H) const { return interp1D(H, h_tab, t_tab); }
    double getPressure(double H)    const { return interp1D(H, h_tab, p_tab); }
    double getDensity(double H)     const { return interp1D(H, h_tab, rho_tab); }
    double getSoundSpeed(double H)  const { return interp1D(H, h_tab, a_tab); }
    double getMach(double V, double H) const { return V / getSoundSpeed(H); }
};
// Класс силовой установки: 4 двигателя Д-30КП (по таблицам и графикам рис. 5-6)
class EngineD30KP {
private:
    int    n_eng;
    double p_nom_kgf;
    double mode_pct;

    // Табличные значения относительной тяги от высоты H (км) и числа M
    vector<double> h_nodes = { 0.0, 2000.0, 4000.0, 6000.0, 8000.0, 11000.0 };
    vector<double> kh_nodes = { 1.00, 0.88, 0.76, 0.64, 0.52, 0.34 };

    double interpH(double H) const {
        if (H <= h_nodes.front()) return kh_nodes.front();
        if (H >= h_nodes.back())  return kh_nodes.back();
        for (size_t i = 0; i + 1 < h_nodes.size(); ++i) {
            if (H >= h_nodes[i] && H <= h_nodes[i + 1]) {
                double t = (H - h_nodes[i]) / (h_nodes[i + 1] - h_nodes[i]);
                return kh_nodes[i] + t * (kh_nodes[i + 1] - kh_nodes[i]);
            }
        }
        return kh_nodes.back();
    }

public:
    EngineD30KP(int n = IL76_ENG_COUNT, double p = D30KP_P_NOM, double pct = THRUST_MODE_PCT)
        : n_eng(n), p_nom_kgf(p), mode_pct(pct) {
    }

    // Суммарная располагаемая тяга в кгс
    double getThrustKgf(double H, double M) const {
        double kh = interpH(H);
        // Скоростная поправка по графику P(M) для Д-30КП
        double km = 1.0 - 0.34 * M + 0.16 * M * M;
        return n_eng * p_nom_kgf * mode_pct * kh * km;
    }

    // Суммарная тяга в Ньютонах
    double getThrustN(double H, double M) const {
        return getThrustKgf(H, M) * G;
    }

    // Удельный расход топлива Cp, кг/(кгс * ч) (по таблицам для режима 0.9 ном.)
    double getSpecificFuelConsumption(double H, double M) const {
        // На земле 0.473 кг/(кгс*ч), на H=11000 м и M=0.8 возрастает до 0.685
        double cp0 = 0.473;
        double d_m = 0.22 * M;
        double d_h = 0.004 * (H / 1000.0);
        return cp0 + d_m + d_h;
    }

    // Секундный массовый расход топлива dm/dt, кг/с
    double getFuelFlowKgPerSec(double H, double M) const {
        double P_kgf = getThrustKgf(H, M);
        double Cp = getSpecificFuelConsumption(H, M);
        return (P_kgf * Cp) / 3600.0;
    }
};

// Класс самолета Ил-76 (геометрия, аэродинамика и ограничения)
class AircraftIL76 {
public:
    double      S;
    double      m0;
    double      cx0;
    double      k_ind;
    Atmosphere  atm;
    EngineD30KP eng;

    AircraftIL76(double m = IL76_MASS_0, double s = IL76_WING_AREA)
        : S(s), m0(m), cx0(0.025), k_ind(0.060) {
    }

    // Допустимый коэффициент подъемной силы Cy_доп(M) по графику рис. 3б
    double getCyAllowed(double M) const {
        if (M <= 0.4) return 1.20;
        if (M >= 0.8) return 0.72;
        return 1.20 - 1.20 * (M - 0.4);
    }

    // Коэффициент подъемной силы Cy(alpha) для чистого крыла (рис. 4, кривая 1)
    double getCy(double alpha) const {
        double cy = 4.20 * alpha;
        return max(-0.5, min(CY_MAX_CLEAN, cy));
    }

    // Поляра самолета Cx(Cy, M) с учетом волнового кризиса при M > 0.72
    double getCx(double cy, double M) const {
        double dcx_m = (M > 0.72) ? 0.15 * pow(M - 0.72, 2) : 0.0;
        return cx0 + k_ind * cy * cy + dcx_m;
    }

    // Подъемная сила Y, Н
    double computeLift(double V, double H, double alpha) const {
        double rho = atm.getDensity(H);
        double q = 0.5 * rho * V * V;
        return getCy(alpha) * S * q;
    }

    // Сила лобового сопротивления X, Н
    double computeDrag(double V, double H, double cy) const {
        double rho = atm.getDensity(H);
        double q = 0.5 * rho * V * V;
        double M = atm.getMach(V, H);
        return getCx(cy, M) * S * q;
    }
};

// Класс одной точки траектории полета
class TrajectoryPoint {
public:
    double time;
    double dist;
    double alt;
    double vel;
    double vel_kmh;
    double vy;
    double theta;
    double alpha;
    double fuel;
    double mass;
    double mach;
    double thrust_kgf;

    TrajectoryPoint(double t = 0, double l = 0, double h = 0, double v = 0,
        double vy_ = 0, double th = 0, double al = 0,
        double f = 0, double m = IL76_MASS_0, double mch = 0, double p = 0)
        : time(t), dist(l), alt(h), vel(v), vel_kmh(v * 3.6), vy(vy_),
        theta(th), alpha(al), fuel(f), mass(m), mach(mch), thrust_kgf(p) {
    }

    void printShort() const {
        cout << fixed << setprecision(1);
        cout << "t=" << setw(5) << time << " с | H=" << setw(6) << alt
            << " м | V=" << setw(5) << vel_kmh << " км/ч | M=" << setprecision(2) << mach
            << setprecision(1) << " | theta=" << setw(4) << theta * 180.0 / PI
            << " град | Gт=" << setw(6) << fuel << " кг\n";
    }
};
// Класс хранения, анализа и экспорта оптимальной траектории
class Trajectory {
private:
    string name;
    vector<TrajectoryPoint> pts;

public:
    Trajectory(const string& n = "Trajectory") : name(n) {}

    void addPoint(const TrajectoryPoint& p) {
        pts.push_back(p);
    }

    void reversePoints() {
        reverse(pts.begin(), pts.end());
    }

    bool empty() const { return pts.empty(); }
    double getTotalTime() const { return pts.empty() ? 0.0 : pts.back().time; }
    double getTotalFuel() const { return pts.empty() ? 0.0 : pts.back().fuel; }
    double getTotalDist() const { return pts.empty() ? 0.0 : pts.back().dist; }
    double getFinalMass() const { return pts.empty() ? IL76_MASS_0 : pts.back().mass; }

    void printSummary() const {
        if (pts.empty()) {
            cout << "Траектория [" << name << "] не найдена!\n";
            return;
        }
        cout << "====================================================================\n";
        cout << "Критерий: " << name << "\n";
        cout << fixed << setprecision(1);
        cout << "Общее время набора и разгона: " << getTotalTime() << " с ("
            << setprecision(2) << getTotalTime() / 60.0 << " мин)\n";
        cout << setprecision(1);
        cout << "Суммарный расход топлива:     " << getTotalFuel() << " кг\n";
        cout << "Горизонтальная дальность L:   " << getTotalDist() / 1000.0 << " км\n";
        cout << "Конечная масса самолета:      " << getFinalMass() << " кг\n";
        cout << "--------------------------------------------------------------------\n";
        for (size_t i = 0; i < pts.size(); ++i) {
            if (i % 5 == 0 || i + 1 == pts.size()) {
                pts[i].printShort();
            }
        }
        cout << "====================================================================\n\n";
    }

    void saveToCSV(const string& filename) const {
        CSVWriter csv(filename);
        csv.writeHeader({ "time_s", "distance_m", "altitude_m", "velocity_ms",
                         "velocity_kmh", "vy_ms", "theta_deg", "alpha_deg",
                         "fuel_kg", "mass_kg", "mach", "thrust_kgf" });
        for (const auto& p : pts) {
            csv.writeRow({ p.time, p.dist, p.alt, p.vel, p.vel_kmh, p.vy,
                          p.theta * 180.0 / PI, p.alpha * 180.0 / PI,
                          p.fuel, p.mass, p.mach, p.thrust_kgf });
        }
    }
};

// Решатель задачи оптимального управления методом динамического программирования
class DynamicProgrammingSolver {
private:
    int nh;
    int nv;

    struct DPNode {
        double cost = 1e18;
        double time = 0.0;
        double fuel = 0.0;
        double mass = IL76_MASS_0;
        double dist = 0.0;
        double vy = 0.0;
        double theta = 0.0;
        double alpha = 0.0;
        double thrust_kgf = 0.0;
        int    prev_i = -1;
        int    prev_j = -1;
    };

public:
    DynamicProgrammingSolver(int grid_h = 30, int grid_v = 30)
        : nh(grid_h), nv(grid_v) {
    }

    // mode = 1: минимум времени (T -> min)
    // mode = 2: минимум расхода топлива (G_т -> min)
    Trajectory solve(const AircraftIL76& ac, int mode) const {
        double dh = (H_END - H_START) / nh;
        double dv = (V_END - V_START) / nv;

        vector<vector<DPNode>> dp(nh + 1, vector<DPNode>(nv + 1));
        dp[0][0].cost = 0.0;
        dp[0][0].mass = ac.m0;
        dp[0][0].thrust_kgf = ac.eng.getThrustKgf(H_START, ac.atm.getMach(V_START, H_START));

        // Допустимые переходы по сетке (H, V):
        // (1,0) - набор высоты; (0,1) - разгон; (1,1) - совместный набор и разгон
        int di[3] = { 1, 0, 1 };
        int dj[3] = { 0, 1, 1 };

        for (int i = 0; i <= nh; ++i) {
            for (int j = 0; j <= nv; ++j) {
                if (dp[i][j].cost >= 1e17) continue;

                double h1 = H_START + i * dh;
                double v1 = V_START + j * dv;
                double m1 = dp[i][j].mass;

                for (int k = 0; k < 3; ++k) {
                    int ni = i + di[k];
                    int nj = j + dj[k];
                    if (ni > nh || nj > nv) continue;

                    double h2 = H_START + ni * dh;
                    double v2 = V_START + nj * dv;
                    double hm = 0.5 * (h1 + h2);
                    double vm = 0.5 * (v1 + v2);

                    double M = ac.atm.getMach(vm, hm);
                    if (M > M_MAX_LIMIT) continue;

                    double rho = ac.atm.getDensity(hm);
                    double q = 0.5 * rho * vm * vm;
                    double P_kgf = ac.eng.getThrustKgf(hm, M);
                    double P_N = P_kgf * G;
                    double m_dot = ac.eng.getFuelFlowKgPerSec(hm, M);
                    double cy_lim = ac.getCyAllowed(M);

                    double dH = h2 - h1;
                    double dV = v2 - v1;

                    double dt = 0.0, th = 0.0, al = 0.0, vy = 0.0;
                    bool valid = false;

                    if (di[k] == 0) {
                        // Горизонтальный разгон (theta = 0, dH = 0)
                        th = 0.0;
                        vy = 0.0;
                        double cy = (m1 * G) / (q * ac.S);
                        if (cy <= cy_lim) {
                            al = cy / 4.20;
                            double X = ac.computeDrag(vm, hm, cy);
                            double ax = (P_N * cos(al + PHI_ENG) - X) / m1;
                            if (ax > 0.05) {
                                dt = dV / ax;
                                valid = true;
                            }
                        }
                    }
                    else {
                        // Набор высоты или набор высоты с разгоном
                        double cy0 = (m1 * G) / (q * ac.S);
                        if (cy0 <= cy_lim) {
                            double al0 = cy0 / 4.20;
                            double X0 = ac.computeDrag(vm, hm, cy0);
                            double dvdh = dV / dH;
                            double sin_th = (P_N * cos(al0 + PHI_ENG) - X0) /
                                (m1 * G * (1.0 + (vm / G) * dvdh));

                            if (sin_th > 0.008 && sin_th < sin(THETA_MAX)) {
                                th = asin(sin_th);
                                double cy = (m1 * G * cos(th)) / (q * ac.S);
                                if (cy <= cy_lim) {
                                    al = cy / 4.20;
                                    vy = vm * sin(th);
                                    dt = dH / vy;
                                    valid = true;
                                }
                            }
                        }
                    }

                    if (!valid || dt <= 0.0) continue;

                    double df = m_dot * dt;
                    if (m1 - df < IL76_MIN_MASS) continue;

                    double step_cost = (mode == 1) ? dt : df;

                    if (dp[i][j].cost + step_cost < dp[ni][nj].cost) {
                        dp[ni][nj].cost = dp[i][j].cost + step_cost;
                        dp[ni][nj].time = dp[i][j].time + dt;
                        dp[ni][nj].fuel = dp[i][j].fuel + df;
                        dp[ni][nj].mass = m1 - df;
                        dp[ni][nj].dist = dp[i][j].dist + vm * cos(th) * dt;
                        dp[ni][nj].vy = vy;
                        dp[ni][nj].theta = th;
                        dp[ni][nj].alpha = al;
                        dp[ni][nj].thrust_kgf = P_kgf;
                        dp[ni][nj].prev_i = i;
                        dp[ni][nj].prev_j = j;
                    }
                }
            }
        }

        string title = (mode == 1) ? "Минимум времени набора (T -> min)"
            : "Минимум расхода топлива (Gт -> min)";
        Trajectory tr(title);

        int ci = nh, cj = nv;
        while (ci != -1 && cj != -1) {
            double h = H_START + ci * dh;
            double v = V_START + cj * dv;
            const DPNode& nd = dp[ci][cj];
            tr.addPoint(TrajectoryPoint(nd.time, nd.dist, h, v, nd.vy, nd.theta,
                nd.alpha, nd.fuel, nd.mass,
                ac.atm.getMach(v, h), nd.thrust_kgf));
            int pi = nd.prev_i;
            int pj = nd.prev_j;
            ci = pi;
            cj = pj;
        }
        tr.reversePoints();
        return tr;
    }
};
int main() {
    setlocale(LC_ALL, "Russian");

    try {
        cout << "Расчет оптимальной траектории набора высоты и разгона самолета Ил-76\n";
        cout << "Вариант 9: H0 = 400 м -> Hk = 6500 м, V0 = 320 км/ч -> Vk = 800 км/ч, режим 90%\n\n";

        AircraftIL76 il76;
        DynamicProgrammingSolver solver(30, 30);

        Trajectory tr_time = solver.solve(il76, 1);
        Trajectory tr_fuel = solver.solve(il76, 2);

        tr_time.printSummary();
        tr_fuel.printSummary();

        tr_time.saveToCSV("il76_min_time.csv");
        tr_fuel.saveToCSV("il76_min_fuel.csv");

        ofstream rep("il76_report.txt");
        rep << "Отчет по семестровому ДЗ (Вариант 9 - Ил-76)\n";
        rep << fixed << setprecision(2);
        rep << "1. Критерий минимума времени:\n";
        rep << "   Время = " << tr_time.getTotalTime() << " с, Топливо = "
            << tr_time.getTotalFuel() << " кг, Дальность = "
            << tr_time.getTotalDist() / 1000.0 << " км\n";
        rep << "2. Критерий минимума расхода топлива:\n";
        rep << "   Время = " << tr_fuel.getTotalTime() << " с, Топливо = "
            << tr_fuel.getTotalFuel() << " кг, Дальность = "
            << tr_fuel.getTotalDist() / 1000.0 << " км\n";
        rep.close();

        cout << "Файлы il76_min_time.csv, il76_min_fuel.csv и il76_report.txt сохранены.\n";
        cout << "Запуск скрипта построения графиков plot.py...\n";

        system("python plot.py");
    }
    catch (const exception& e) {
        cerr << "Ошибка выполнения: " << e.what() << "\n";
        return 1;
    }

    return 0;
}
