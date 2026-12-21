#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <algorithm>
#include <locale.h>

using namespace std;

class TelemetryFilter {
private:
    vector<vector<string>> data;
    string hdr;
    size_t tot = 0;

public:
    bool loadFromCSV(const string& fn) {
        ifstream fin(fn);
        if (!fin.is_open()) return false;
        data.clear();
        getline(fin, hdr);
        string line;
        while (getline(fin, line)) {
            if (line.empty()) continue;
            stringstream ss(line);
            string cell;
            vector<string> row;
            while (getline(ss, cell, ',')) {
                row.push_back(cell);
            }
            if (row.size() >= 5) data.push_back(row);
        }
        tot = data.size();
        fin.close();
        return true;
    }

    void filterData() {
        auto isValidAltitude = [](double h) { return h >= 0 && h <= 20000; };
        auto isValidSpeed = [](double v) { return v >= 0 && v <= 500; };

        auto it = remove_if(data.begin(), data.end(), [&](const vector<string>& r) {
            double h = stod(r[1]);
            double v = stod(r[2]);
            return !isValidAltitude(h) || !isValidSpeed(v);
        });
        data.erase(it, data.end());
    }

    bool saveToCSV(const string& fn) {
        ofstream fout(fn);
        if (!fout.is_open()) return false;
        fout << hdr << "\n";
        for (const auto& r : data) {
            for (size_t i = 0; i < r.size(); ++i) {
                fout << r[i] << (i + 1 < r.size() ? "," : "");
            }
            fout << "\n";
        }
        fout.close();
        return true;
    }

    void printFilteredStats() {
        cout << "Всего записей: " << tot << "\n";
        cout << "Валидных записей: " << data.size() << "\n";
        cout << "Удалено: " << (tot - data.size()) << "\n";
    }
};

int main() {
    setlocale(LC_ALL, "Russian");
    ofstream test("telemetry.csv");
    test << "time,altitude,speed,heading,fuel\n"
         << "0,1000,250,45,80\n"
         << "1,1050,255,46,79\n"
         << "2,-50,260,47,78\n"
         << "3,1100,1000,48,77\n"
         << "4,1150,265,49,76\n";
    test.close();

    TelemetryFilter tf;
    if (tf.loadFromCSV("telemetry.csv")) {
        tf.filterData();
        tf.saveToCSV("telemetry_filtered.csv");
        tf.printFilteredStats();
    }
    return 0;
}
