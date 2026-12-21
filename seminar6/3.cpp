#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>
#include <locale.h>

using namespace std;

struct TelemetryData {
    double t, h, v, hd, f;
};

class TelemetryLogger {
private:
    int f_idx = 1;
    size_t cnt = 0;
    size_t max_rec = 1000;
    ofstream fout;

    string makeName(int i) {
        string s = to_string(i);
        while (s.size() < 3) s = "0" + s;
        return "telemetry_" + s + ".bin";
    }

    void openCurrent() {
        if (fout.is_open()) fout.close();
        fout.open(makeName(f_idx), ios::binary | ios::app);
    }

public:
    TelemetryLogger() {
        openCurrent();
    }

    ~TelemetryLogger() {
        if (fout.is_open()) fout.close();
    }

    void rotateFileIfNeeded() {
        if (cnt >= max_rec) {
            f_idx++;
            cnt = 0;
            openCurrent();
        }
    }

    bool logData(double t, double h, double v, double hd, double f) {
        rotateFileIfNeeded();
        if (!fout.is_open()) return false;
        TelemetryData d = {t, h, v, hd, f};
        fout.write(reinterpret_cast<char*>(&d), sizeof(TelemetryData));
        fout.flush();
        cnt++;
        return fout.good();
    }

    vector<TelemetryData> readLogFile(const string& fn) {
        vector<TelemetryData> res;
        ifstream fin(fn, ios::binary);
        if (!fin.is_open()) return res;
        fin.seekg(0, ios::end);
        streamsize sz = fin.tellg();
        fin.seekg(0, ios::beg);
        size_t n = sz / sizeof(TelemetryData);
        res.resize(n);
        if (n > 0) {
            fin.read(reinterpret_cast<char*>(res.data()), sz);
        }
        fin.close();
        return res;
    }

    void printLogSummary() {
        string fn = makeName(f_idx);
        vector<TelemetryData> d = readLogFile(fn);
        cout << "Файл: " << fn << ", записей: " << d.size() << "\n";
        cout << fixed << setprecision(1);
        for (const auto& r : d) {
            cout << "Time: " << r.t << ", Altitude: " << r.h
                 << ", Speed: " << r.v << ", Heading: " << r.hd
                 << ", Fuel: " << r.f << "\n";
        }
    }
};

int main() {
    setlocale(LC_ALL, "Russian");
    TelemetryLogger lg;
    lg.logData(0.0, 100.0, 25.0, 45.0, 80.0);
    lg.logData(1.0, 105.0, 27.0, 46.0, 79.5);
    lg.logData(2.0, 110.0, 29.0, 47.0, 79.0);
    lg.printLogSummary();
    return 0;
}
