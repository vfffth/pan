#include <iostream>
#include <vector>
#include <iomanip>
#include <locale.h>

using namespace std;

struct Point {
    double x, y, z;
};

class Rocket {
private:
    double m, vx, vy, vz, x, y, z;
public:
    Rocket(double m_, double vx_, double vy_, double vz_)
        : m(m_), vx(vx_), vy(vy_), vz(vz_), x(0), y(0), z(0) {}

    void changeVelocity(double dvx, double dvy, double dvz) {
        vx += dvx;
        vy += dvy;
        vz += dvz;
    }

    void updatePosition(double dt) {
        x += vx * dt;
        y += vy * dt;
        z += vz * dt;
    }

    Point getPosition() const {
        return {x, y, z};
    }
};

int main() {
    setlocale(LC_ALL, "Russian");
    vector<Rocket> sq;
    sq.reserve(5);
    sq.emplace_back(1000, 10, 0, 50);
    sq.emplace_back(900, 15, -5, 40);
    sq.emplace_back(1100, 8, 4, 45);
    sq.emplace_back(950, 12, 2, 55);
    sq.emplace_back(1050, 20, -3, 35);

    vector<vector<Point>> tr(5);
    double dt = 1.0, T = 10.0;

    for (double t = 0; t <= T; t += dt) {
        for (size_t i = 0; i < sq.size(); ++i) {
            sq[i].updatePosition(dt);
            tr[i].push_back(sq[i].getPosition());
        }
    }

    cout << fixed << setprecision(1);
    for (size_t i = 0; i < sq.size(); ++i) {
        Point p = tr[i].back();
        cout << "Ракета " << i + 1 << ": (" << p.x << ", " << p.y << ", " << p.z << ")\n";
    }

    return 0;
}
