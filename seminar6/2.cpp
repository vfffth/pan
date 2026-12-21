#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <algorithm>
#include <iomanip>
#include <locale.h>

using namespace std;

struct Target {
    int id;
    string name;
    double x, y, z, pr, dist;
};

class TargetManager {
private:
    vector<Target> tg;
    string fn = "targets.txt";

public:
    void addTarget(int id, const string& name, double x, double y, double z, double pr, double dist) {
        tg.push_back({id, name, x, y, z, pr, dist});
    }

    bool removeTarget(int id) {
        auto it = remove_if(tg.begin(), tg.end(), [id](const Target& t) {
            return t.id == id;
        });
        if (it == tg.end()) return false;
        tg.erase(it, tg.end());
        return true;
    }

    void saveTargetsToFile() {
        ofstream fout(fn);
        fout << fixed << setprecision(1);
        for (const auto& t : tg) {
            fout << t.id << "," << t.name << "," << t.x << "," << t.y << ","
                 << t.z << "," << t.pr << "," << t.dist << "\n";
        }
        fout.close();
    }

    void loadTargetsFromFile() {
        ifstream fin(fn);
        if (!fin.is_open()) return;
        tg.clear();
        string line;
        while (getline(fin, line)) {
            if (line.empty()) continue;
            stringstream ss(line);
            string s;
            Target t;
            getline(ss, s, ','); t.id = stoi(s);
            getline(ss, t.name, ',');
            getline(ss, s, ','); t.x = stod(s);
            getline(ss, s, ','); t.y = stod(s);
            getline(ss, s, ','); t.z = stod(s);
            getline(ss, s, ','); t.pr = stod(s);
            getline(ss, s, ','); t.dist = stod(s);
            tg.push_back(t);
        }
        fin.close();
    }

    vector<Target> getHighPriorityTargets(double min_p) {
        vector<Target> res;
        for (const auto& t : tg) {
            if (t.pr >= min_p) res.push_back(t);
        }
        return res;
    }

    void sortByDistance() {
        sort(tg.begin(), tg.end(), [](const Target& a, const Target& b) {
            return a.dist < b.dist;
        });
    }

    void printTargets() {
        cout << "Цели в системе:\n" << fixed << setprecision(1);
        for (const auto& t : tg) {
            cout << "ID: " << t.id << ", " << t.name << ", Position: ("
                 << t.x << ", " << t.y << ", " << t.z << "), Priority: "
                 << t.pr << ", Distance: " << t.dist << "\n";
        }
    }
};

int main() {
    setlocale(LC_ALL, "Russian");
    TargetManager tm;
    tm.addTarget(1, "Name1", 100.5, 200.3, 50.0, 0.8, 1500.0);
    tm.addTarget(2, "Name2", 150.2, 180.7, 300.0, 0.9, 2000.0);
    tm.addTarget(3, "Name3", 50.0, 50.0, 10.0, 0.1, 500.0);
    tm.saveTargetsToFile();

    tm.loadTargetsFromFile();
    tm.addTarget(4, "Name4", 200.0, 100.0, 20.0, 0.7, 1800.0);
    tm.printTargets();
    return 0;
}
