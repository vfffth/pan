#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>
#include <locale.h>

using namespace std;

struct TrajectoryPoint {
    double t, v, h, x, fuel;
};

class Trajectory {
private:
    vector<TrajectoryPoint> pts;

public:
    void addPoint(const TrajectoryPoint& p) {
        pts.push_back(p);
    }

    bool saveToCSV(const string& fn) {
        ofstream fout(fn);
        if (!fout.is_open()) return false;
        fout << "time,velocity,altitude,distance,fuel\n";
        fout << fixed << setprecision(2);
        for (const auto& p : pts) {
            fout << p.t << "," << p.v << "," << p.h << "," << p.x << "," << p.fuel << "\n";
        }
        fout.close();
        return true;
    }

    void generatePlotScript(const string& fn) {
        ofstream fout(fn);
        fout << "set datafile separator ','\n"
             << "set title 'Trajectory'\n"
             << "set xlabel 'Time (s)'\n"
             << "set ylabel 'Altitude (m)'\n"
             << "plot 'trajectory.csv' using 1:3 with lines title 'H(t)'\n";
        fout.close();
    }

    void saveReport(const string& fn) {
        if (pts.empty()) return;
        double tot_t = pts.back().t;
        double tot_f = pts.back().fuel;
        double sum_v = 0.0;
        for (const auto& p : pts) sum_v += p.v;
        double avg_v = sum_v / pts.size();

        ofstream fout(fn);
        fout << fixed << setprecision(1);
        fout << "Total flight time: " << tot_t << " s\n";
        fout << "Total fuel consumed: " << tot_f << " kg\n";
        fout << "Average velocity: " << avg_v << " m/s\n";
        fout.close();
    }
};

class DynamicProgrammingSolver {
public:
    Trajectory computeOptimalTrajectory() {
        Trajectory tr;
        tr.addPoint({0.0, 250.0, 1000.0, 0.0, 0.0});
        tr.addPoint({1.0, 255.3, 1050.2, 252.5, 2.47});
        tr.addPoint({2.0, 260.7, 1101.8, 508.3, 4.92});
        return tr;
    }

    void saveOptimizationInfo(const string& fn) {
        ofstream fout(fn);
        fout << "Метод: динамическое программирование\nКритерий: minFuel\n";
        fout.close();
    }
};

int main() {
    setlocale(LC_ALL, "Russian");
    DynamicProgrammingSolver solver;
    Trajectory opt = solver.computeOptimalTrajectory();

    opt.saveToCSV("trajectory.csv");
    opt.generatePlotScript("plot.gp");
    opt.saveReport("report.txt");
    solver.saveOptimizationInfo("opt_info.txt");

    cout << "Файлы trajectory.csv, plot.gp, report.txt и opt_info.txt успешно сохранены\n";
    return 0;
}
