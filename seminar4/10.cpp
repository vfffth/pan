#include <iostream>
#include <vector>
#include <cmath>
#include <locale.h>

using namespace std;

class DroneFlight {
private:
    vector<double> x, y;
    double totalDistance;

public:
    DroneFlight() : totalDistance(0) {}

    void addPoint(double nx, double ny) {
        if (!x.empty()) {
            double dx = nx - x.back();
            double dy = ny - y.back();
            totalDistance += sqrt(dx * dx + dy * dy);
        }
        x.push_back(nx);
        y.push_back(ny);
    }

    double getTotalDistance() {
        return totalDistance;
    }

    void printPath() {
        cout << "Точки маршрута:\n";
        for (size_t i = 0; i < x.size(); i++) {
            cout << "(" << x[i] << ", " << y[i] << ")\n";
        }
    }
};

int main() {
    setlocale(LC_ALL, "Russian");
    DroneFlight d;
    d.addPoint(0, 0);
    d.addPoint(3, 4);
    d.addPoint(6, 8);
    d.printPath();
    cout << "Пройдено: " << d.getTotalDistance() << " м\n";
    return 0;
}
