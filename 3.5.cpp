#include <iostream>
#include <vector>
#include <iomanip>
#include <locale.h>

using namespace std;

struct Point {
    double x, y, z;
};

int main() {
    setlocale(LC_ALL, "Russian");
    double vx = 30.0, vy = 20.0, vz = 40.0;
    double dt = 1.0, tm = 5.0;
    double x = 0.0, y = 0.0, z = 0.0;

    vector<Point> tr;
    tr.reserve(static_cast<size_t>(tm / dt) + 2);

    cout << setw(6) << "t" << setw(10) << "x" << setw(10) << "y" << setw(10) << "z\n";
    cout << fixed << setprecision(1);

    for (double t = 0.0; t <= tm + 1e-9; t += dt) {
        tr.push_back({x, y, z});
        cout << setw(6) << t << setw(10) << x << setw(10) << y << setw(10) << z << "\n";
        x += vx * dt;
        y += vy * dt;
        z += vz * dt;
    }

    return 0;
}
