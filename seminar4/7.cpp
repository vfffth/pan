#include <iostream>
#include <iomanip>
#include <locale.h>

using namespace std;

class FlightComputer {
private:
    double altitude, velocity, fuel, thrust, time;

public:
    FlightComputer(double h, double v, double f, double T)
        : altitude(h), velocity(v), fuel(f), thrust(T), time(0) {}

    void simulateStep(double dt) {
        velocity += (thrust / 1000.0 - 9.8) * dt;
        altitude += velocity * dt;
        fuel -= dt * 2.0;
        time += dt;
    }

    void printStatus() {
        cout << fixed << setprecision(1);
        cout << "t=" << time << "с: высота=" << altitude << "м, скорость="
             << velocity << "м/с, топливо=" << fuel << "\n";
    }
};

int main() {
    setlocale(LC_ALL, "Russian");
    FlightComputer fc(0, 0, 100, 12000);
    for (int i = 0; i < 5; i++) {
        fc.simulateStep(0.5);
        fc.printStatus();
    }
    return 0;
}
