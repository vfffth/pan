#include <iostream>
#include <locale.h>

using namespace std;

class Gyroscope {
private:
    double angularVelocity;
    bool calibrationRequired;

public:
    Gyroscope(double w, bool c) : angularVelocity(w), calibrationRequired(c) {}

    void calibrate() {
        calibrationRequired = false;
    }

    void printStatus() {
        cout << "Скорость: " << angularVelocity << " °/с | "
             << (calibrationRequired ? "Калибровка требуется" : "Калибровка не требуется") << "\n";
    }
};

int main() {
    setlocale(LC_ALL, "Russian");
    Gyroscope g1(120.5, true);
    g1.printStatus();
    g1.calibrate();
    g1.printStatus();
    return 0;
}
