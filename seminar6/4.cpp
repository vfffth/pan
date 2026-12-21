#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <cmath>
#include <iomanip>
#include <locale.h>

using namespace std;

struct Waypoint {
    int id;
    double x, y, z, v;
    string desc;
};

class WaypointManager {
private:
    vector<Waypoint> wp;
    size_t cur = 0;
    string fn = "waypoints.txt";

public:
    void addWaypoint(int id, double x, double y, double z, double v, const string& desc) {
        wp.push_back({id, x, y, z, v, desc});
    }

    bool saveRoute() {
        ofstream fout(fn);
        if (!fout.is_open()) return false;
        fout << fixed << setprecision(1);
        for (const auto& w : wp) {
            fout << w.id << "," << w.x << "," << w.y << "," << w.z << ","
                 << w.v << "," << w.desc << "\n";
        }
        fout.close();
        return true;
    }

    bool loadRoute() {
        ifstream fin(fn);
        if (!fin.is_open()) return false;
        wp.clear();
        cur = 0;
        string line;
        while (getline(fin, line)) {
            if (line.empty()) continue;
            stringstream ss(line);
            string s;
            Waypoint w;
            getline(ss, s, ','); w.id = stoi(s);
            getline(ss, s, ','); w.x = stod(s);
            getline(ss, s, ','); w.y = stod(s);
            getline(ss, s, ','); w.z = stod(s);
            getline(ss, s, ','); w.v = stod(s);
            getline(ss, w.desc);
            wp.push_back(w);
        }
        fin.close();
        return true;
    }

    double calculateTotalDistance() {
        double d = 0.0;
        for (size_t i = 1; i < wp.size(); ++i) {
            double dx = wp[i].x - wp[i - 1].x;
            double dy = wp[i].y - wp[i - 1].y;
            double dz = wp[i].z - wp[i - 1].z;
            d += sqrt(dx * dx + dy * dy + dz * dz);
        }
        return d;
    }

    Waypoint getCurrentWaypoint() {
        return wp[cur];
    }

    Waypoint getNextWaypoint() {
        if (cur + 1 < wp.size()) return wp[cur + 1];
        return wp[cur];
    }

    bool checkWaypointReached(double x, double y, double z) {
        if (cur >= wp.size()) return false;
        double dx = wp[cur].x - x;
        double dy = wp[cur].y - y;
        double dz = wp[cur].z - z;
        if (sqrt(dx * dx + dy * dy + dz * dz) < 5.0) {
            if (cur + 1 < wp.size()) cur++;
            return true;
        }
        return false;
    }

    size_t size() {
        return wp.size();
    }
};

int main() {
    setlocale(LC_ALL, "Russian");
    WaypointManager wm;
    wm.addWaypoint(1, 0.0, 0.0, 100.0, 25.0, "Start");
    wm.addWaypoint(2, 100.0, 50.0, 150.0, 30.0, "CheckpointA");
    wm.addWaypoint(3, 200.0, 100.0, 200.0, 35.0, "CheckpointB");
    wm.saveRoute();

    if (wm.loadRoute()) {
        Waypoint c = wm.getCurrentWaypoint();
        Waypoint nx = wm.getNextWaypoint();
        cout << fixed << setprecision(1);
        cout << "Маршрут загружен: " << wm.size() << " точек\n";
        cout << "Общее расстояние: " << wm.calculateTotalDistance() << " метров\n";
        cout << "Текущая точка: " << c.desc << " (" << c.x << ", " << c.y << ", " << c.z << ")\n";
        cout << "Следующая точка: " << nx.desc << " (" << nx.x << ", " << nx.y << ", " << nx.z << ")\n";
    }
    return 0;
}
