#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <iomanip>
#include <locale.h>

using namespace std;

class Aircraft {
public:
    double mass = 0, S = 0, Cx = 0, Cy = 0, P = 0, Cp = 0;

    bool loadFromFile(const string& fn) {
        ifstream fin(fn);
        if (!fin.is_open()) return false;
        string line;
        while (getline(fin, line)) {
            size_t pos = line.find('=');
            if (pos == string::npos) continue;
            string k = line.substr(0, pos);
            double v = stod(line.substr(pos + 1));
            if (k == "mass") mass = v;
            else if (k == "wing_area") S = v;
            else if (k == "Cx") Cx = v;
            else if (k == "Cy") Cy = v;
            else if (k == "max_thrust") P = v;
            else if (k == "specific_consumption") Cp = v;
        }
        fin.close();
        return true;
    }
};

class Environment {
private:
    struct Row {
        double h, rho, p;
    };
    vector<Row> tab;

public:
    bool loadAtmosphereTable(const string& fn) {
        ifstream fin(fn);
        if (!fin.is_open()) return false;
        tab.clear();
        string line;
        getline(fin, line);
        while (getline(fin, line)) {
            if (line.empty()) continue;
            stringstream ss(line);
            string s;
            Row r;
            getline(ss, s, ','); r.h = stod(s);
            getline(ss, s, ','); r.rho = stod(s);
            getline(ss, s, ','); r.p = stod(s);
            tab.push_back(r);
        }
        fin.close();
        return !tab.empty();
    }

    double getDensity(double h) {
        if (tab.empty()) return 1.225;
        if (h <= tab.front().h) return tab.front().rho;
        if (h >= tab.back().h) return tab.back().rho;
        for (size_t i = 0; i + 1 < tab.size(); ++i) {
            if (h >= tab[i].h && h <= tab[i + 1].h) {
                double k = (h - tab[i].h) / (tab[i + 1].h - tab[i].h);
                return tab[i].rho + k * (tab[i + 1].rho - tab[i].rho);
            }
        }
        return tab.back().rho;
    }
};

int main() {
    setlocale(LC_ALL, "Russian");
    ofstream f1("aircraft_params.txt");
    f1 << "mass=18400\nwing_area=62\nCx=0.02\nCy=3.45\nmax_thrust=14500\nspecific_consumption=0.75\n";
    f1.close();

    ofstream f2("atmosphere.csv");
    f2 << "altitude,density,pressure\n0,1.225,101325\n1000,1.112,89880\n2000,1.007,79500\n";
    f2.close();

    Aircraft ac;
    Environment env;
    if (ac.loadFromFile("aircraft_params.txt") && env.loadAtmosphereTable("atmosphere.csv")) {
        cout << "Масса ЛА: " << ac.mass << " кг, тяга: " << ac.P << " Н\n";
        cout << "Плотность на высоте 1500 м: " << env.getDensity(1500.0) << " кг/м^3\n";
    }
    return 0;
}
