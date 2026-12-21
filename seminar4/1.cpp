#include <iostream>
#include <locale.h>

using namespace std;

class Sensor {
private:
    double signalStrength;
    bool isActive;

public:
    Sensor(double s) {
        signalStrength = (s < 0) ? 0 : s;
        isActive = true;
    }

    void activate() {
        isActive = true;
    }

    void deactivate() {
        isActive = false;
    }

    void setSignalStrength(double s) {
        signalStrength = (s < 0) ? 0 : s;
    }

    double getSignalStrength() {
        return signalStrength;
    }

    void printStatus() {
        cout << (isActive ? "Датчик активен" : "Датчик выключен")
             << " | Сила сигнала: " << signalStrength << " дБ\n";
    }
};

int main() {
    setlocale(LC_ALL, "Russian");
    Sensor s1(45.5);
    s1.printStatus();
    s1.setSignalStrength(-10);
    s1.printStatus();
    s1.deactivate();
    s1.printStatus();
    return 0;
}
