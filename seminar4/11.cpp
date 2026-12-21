#include <iostream>
#include <iomanip>
#include <locale.h>

using namespace std;

class Engine {
private:
    double thrust, fuelFlow, fuel;

public:
    Engine(double T, double ff, double f) : thrust(T), fuelFlow(ff), fuel(f) {}

    double getThrust() {
        return hasFuel() ? thrust : 0.0;
    }

    bool hasFuel() {
        return fuel > 0;
    }

    void burn(double dt) {
        if (hasFuel()) {
            fuel -= fuelFlow * dt;
            if (fuel < 0) fuel = 0;
        }
    }

    double getFuel() {
        return fuel;
    }
};

class Navigation {
private:
    double altitude, velocity, acceleration, mass;

public:
    Navigation(double h, double v, double m)
        : altitude(h), velocity(v), acceleration(0), mass(m) {}

    void update(double T, double dt) {
        acceleration = T / mass - 9.81;
        velocity += acceleration * dt;
        altitude += velocity * dt;
    }

    void printStatus(double t) {
        cout << fixed << setprecision(2);
        cout << "t=" << t << "с | h=" << altitude << "м | v="
             << velocity << "м/с | a=" << acceleration << "м/с^2\n";
    }

    double getAltitude() {
        return altitude;
    }
};

class AutonomousFlightSystem {
private:
    Engine engine;
    Navigation nav;
    double time;

public:
    AutonomousFlightSystem(Engine e, Navigation n)
        : engine(e), nav(n), time(0) {}

    void simulate(double dt, double T_max) {
        while (time < T_max && engine.hasFuel()) {
            engine.burn(dt);
            nav.update(engine.getThrust(), dt);
            nav.printStatus(time);
            time += dt;
        }
    }

    void printSummary() {
        cout << "--- Полет завершен ---\n";
        cout << "Итоговая высота: " << nav.getAltitude() << " м\n";
        cout << "Оставшееся топливо: " << engine.getFuel() << " кг\n";
    }
};

int main() {
    setlocale(LC_ALL, "Russian");
    Engine e(20000, 10, 50);
    Navigation n(0, 0, 1000);
    AutonomousFlightSystem sys(e, n);

    sys.simulate(1.0, 10.0);
    sys.printSummary();
    return 0;
}
