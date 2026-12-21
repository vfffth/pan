#include <iostream>
#include <locale.h>

using namespace std;

class Autopilot {
private:
    double courseAngle, altitude;

public:
    Autopilot(double c, double h) : courseAngle(c), altitude(h) {}

    void changeCourse(double d) {
        courseAngle += d;
    }

    void changeAltitude(double d) {
        altitude += d;
    }

    void printStatus() {
        cout << "Курс: " << courseAngle << "°, высота: " << altitude << " м\n";
    }
};

int main() {
    setlocale(LC_ALL, "Russian");
    Autopilot a1(90, 1000);
    a1.changeCourse(10);
    a1.changeAltitude(500);
    a1.printStatus();
    return 0;
}
