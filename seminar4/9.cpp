#include <iostream>
#include <locale.h>

using namespace std;

class AutonomousControl {
private:
    double altitude, thrust, targetAltitude;

public:
    AutonomousControl(double h, double T, double th)
        : altitude(h), thrust(T), targetAltitude(th) {}

    void updateControl() {
        if (altitude < targetAltitude) {
            thrust += 100;
        } else {
            thrust -= 100;
        }
    }

    void simulateStep(double dt) {
        altitude += (thrust / 500.0) * dt;
    }

    void printStatus() {
        cout << "Высота: " << altitude << "м, тяга: " << thrust << "\n";
    }
};

int main() {
    setlocale(LC_ALL, "Russian");
    AutonomousControl ac(0, 2000, 5000);
    for (int i = 0; i < 5; ++i) {
        ac.updateControl();
        ac.simulateStep(1.0);
        ac.printStatus();
    }
    return 0;
}
