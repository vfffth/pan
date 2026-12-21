#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <cmath>
#include <iomanip>
#include <locale.h>

using namespace std;

struct Pt {
    double x, y, z, v, t;
};

class TrajectoryLogger {
private:
    string fn;
    vector<Pt> pts;

public:
    TrajectoryLogger(const string& f) : fn(f) {}

    void addPoint(double x, double y, double z, double v, double t) {
        pts.push_back({x, y, z, v, t});
    }

    bool saveToCSV() {
        ofstream fout(fn);
        if (!fout.is_open()) return false;
        fout << "time,x,y,z,speed\n";
        fout << fixed << setprecision(1);
        for (const auto& p : pts) {
            fout << p.t << "," << p.x << "," << p.y << "," << p.z << "," << p.v << "\n";
        }
        fout.close();
        return true;
    }

    bool loadFromCSV() {
        ifstream fin(fn);
        if (!fin.is_open()) return false;
        pts.clear();
        string line;
        getline(fin, line);
        while (getline(fin, line)) {
            if (line.empty()) continue;
            stringstream ss(line);
            string s;
            Pt p;
            getline(ss, s, ','); p.t = stod(s);
            getline(ss, s, ','); p.x = stod(s);
            getline(ss, s, ','); p.y = stod(s);
            getline(ss, s, ','); p.z = stod(s);
            getline(ss, s, ','); p.v = stod(s);
            pts.push_back(p);
        }
        fin.close();
        return true;
    }

    double calculateTotalDistance() {
        double d = 0.0;
        for (size_t i = 1; i < pts.size(); ++i) {
            double dx = pts[i].x - pts[i - 1].x;
            double dy = pts[i].y - pts[i - 1].y;
            double dz = pts[i].z - pts[i - 1].z;
            d += sqrt(dx * dx + dy * dy + dz * dz);
        }
        return d;
    }

    double findMaxSpeed() {
        double mx = 0.0;
        for (const auto& p : pts) {
            if (p.v > mx) mx = p.v;
        }
        return mx;
    }

    void printStatistics() {
        cout << fixed << setprecision(2);
        cout << "Точек: " << pts.size() << "\n";
        cout << "Общее расстояние: " << calculateTotalDistance() << " м\n";
        cout << "Максимальная скорость: " << findMaxSpeed() << " м/с\n";
    }
};

int main() {
    setlocale(LC_ALL, "Russian");
    TrajectoryLogger log("trajectory.csv");
    log.addPoint(10.5, 20.3, 100.0, 25.0, 0.0);
    log.addPoint(15.2, 25.1, 105.0, 27.5, 1.5);
    log.addPoint(20.8, 30.7, 110.0, 30.0, 3.0);

    if (log.saveToCSV()) {
        log.loadFromCSV();
        log.printStatistics();
    }
    return 0;
}
