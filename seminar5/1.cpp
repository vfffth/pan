#include <iostream>
#include <iomanip>
#include <locale.h>

using namespace std;

class Aircraft {
protected:
    double mass;
    double x, y, z;
    double vx, vy, vz;

public:
    Aircraft(double m, double x0, double y0, double z0, double vx0, double vy0, double vz0)
        : mass(m), x(x0), y(y0), z(z0), vx(vx0), vy(vy0), vz(vz0) {}

    void updatePosition(double dt) {
        x += vx * dt;
        y += vy * dt;
        z += vz * dt;
    }

    virtual void printStatus() {
        cout << fixed << setprecision(2);
        cout << "Высота z: " << z << " м, скорость vz: " << vz << " м/с\n";
    }

    virtual ~Aircraft() {}
};

class JetAircraft : public Aircraft {
private:
    double thrust, Cd, S, rho, fuel, g;

public:
    JetAircraft(double m, double z0, double vz0, double T, double cd, double s, double r, double f)
        : Aircraft(m, 0, 0, z0, 0, 0, vz0), thrust(T), Cd(cd), S(s), rho(r), fuel(f), g(9.81) {}

    double computeDrag() {
        return 0.5 * rho * vz * vz * S * Cd;
    }

    void simulateStep(double dt) {
        double T_cur = (fuel > 0) ? thrust : 0.0;
        if (fuel > 0) {
            fuel -= 5.0 * dt;
            if (fuel < 0) fuel = 0;
        }
        double D = computeDrag();
        double az = (T_cur - D) / mass - g;
        vz += az * dt;
        updatePosition(dt);
    }

    void printStatus() override {
        cout << fixed << setprecision(2);
        cout << "Высота: " << z << " м | Скорость: " << vz
             << " м/с | Топливо: " << fuel << " кг\n";
    }

    bool isClimbing() {
        return fuel > 0 && vz > 0;
    }
};

int main() {
    setlocale(LC_ALL, "Russian");
    JetAircraft jet(10000, 0, 10, 150000, 0.03, 50, 1.225, 200);
    double dt = 0.5;

    while (jet.isClimbing()) {
        jet.simulateStep(dt);
        jet.printStatus();
    }

    return 0;
}
