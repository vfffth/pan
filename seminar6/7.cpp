#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <cmath>
#include <algorithm>
#include <iomanip>
#include <locale.h>

using namespace std;

class WaypointSorter {
private:
    struct Waypoint {
        int id;
        double x, y, z;
        string name;
        double distance;
    };
    vector<Waypoint> wp;

public:
    bool loadWaypoints(const string& fn) {
        ifstream fin(fn);
        if (!fin.is_open()) return false;
        wp.clear();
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
            getline(ss, w.name);
            w.distance = 0.0;
            wp.push_back(w);
        }
        fin.close();
        return true;
    }

    void calculateDistances(double cx, double cy, double cz) {
        for (auto& w : wp) {
            double dx = w.x - cx;
            double dy = w.y - cy;
            double dz = w.z - cz;
            w.distance = sqrt(dx * dx + dy * dy + dz * dz);
        }
    }

    void sortByDistance() {
        auto compareByDistance = [](const Waypoint& a, const Waypoint& b) {
            return a.distance < b.distance;
        };
        sort(wp.begin(), wp.end(), compareByDistance);
    }

    void saveSortedWaypoints(const string& fn) {
        ofstream fout(fn);
        fout << fixed << setprecision(1);
        for (const auto& w : wp) {
            fout << w.id << "," << w.x << "," << w.y << "," << w.z << ","
                 << w.name << "," << w.distance << "\n";
        }
        fout.close();
    }

    void print() {
        cout << fixed << setprecision(1);
        for (const auto& w : wp) {
            cout << w.id << ": " << w.name << " -> " << w.distance << " м\n";
        }
    }
};

int main() {
    setlocale(LC_ALL, "Russian");
    ofstream test("waypoints.txt");
    test << "1,1000,500,2000,CheckpointA\n"
         << "2,2000,1500,2500,CheckpointB\n"
         << "3,500,1000,1500,CheckpointC\n"
         << "4,3000,2000,3000,CheckpointD\n";
    test.close();

    WaypointSorter ws;
    if (ws.loadWaypoints("waypoints.txt")) {
        ws.calculateDistances(800, 600, 1800);
        ws.sortByDistance();
        ws.saveSortedWaypoints("sorted_waypoints.txt");
        ws.print();
    }
    return 0;
}
