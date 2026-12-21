#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <numeric>
#include <iomanip>
#include <locale.h>

using namespace std;

class FuelAnalyzer {
private:
    vector<double> t_data;
    vector<double> f_data;
    vector<double> r_data;
    vector<size_t> anom;

public:
    bool loadData(const string& fn) {
        ifstream fin(fn);
        if (!fin.is_open()) return false;
        t_data.clear(); f_data.clear(); r_data.clear();
        string line;
        getline(fin, line);
        while (getline(fin, line)) {
            if (line.empty()) continue;
            stringstream ss(line);
            string s;
            getline(ss, s, ','); t_data.push_back(stod(s));
            getline(ss, s, ','); f_data.push_back(stod(s));
            getline(ss, s, ','); r_data.push_back(stod(s));
        }
        fin.close();
        return true;
    }

    double calculateAverageConsumption() {
        if (f_data.empty()) return 0.0;
        double s = accumulate(f_data.begin(), f_data.end(), 0.0);
        return s / f_data.size();
    }

    void detectAnomalies() {
        anom.clear();
        double avg = calculateAverageConsumption();
        auto isAnomaly = [avg, threshold = 1.5](double c) {
            return c > avg * threshold;
        };
        for (size_t i = 0; i < f_data.size(); ++i) {
            if (isAnomaly(f_data[i])) anom.push_back(i);
        }
    }

    void generateReport(const string& fn) {
        ofstream fout(fn);
        fout << fixed << setprecision(2);
        fout << "Средний расход топлива: " << calculateAverageConsumption() << "\n";
        fout << "Обнаружено аномалий: " << anom.size() << "\n";
        for (size_t idx : anom) {
            fout << "t = " << t_data[idx] << " с, расход = " << f_data[idx]
                 << ", обороты = " << r_data[idx] << "\n";
        }
        fout.close();
    }
};

int main() {
    setlocale(LC_ALL, "Russian");
    ofstream test("fuel_data.csv");
    test << "time,fuel_consumption,engine_rpm\n"
         << "0,120,8000\n"
         << "1,125,8100\n"
         << "2,130,8200\n"
         << "3,200,8300\n"
         << "4,128,8250\n"
         << "5,126,8150\n";
    test.close();

    FuelAnalyzer fa;
    if (fa.loadData("fuel_data.csv")) {
        fa.detectAnomalies();
        fa.generateReport("fuel_report.txt");
        cout << "Анализ завершен, отчет сохранен в fuel_report.txt\n";
    }
    return 0;
}
