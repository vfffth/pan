#include <iostream>
#include <iomanip>
#include <locale.h>

using namespace std;

class RocketStage {
private:
    double thrust, burnTime, mass;

public:
    RocketStage(double T, double t, double m) : thrust(T), burnTime(t), mass(m) {}

    double getDeltaV() {
        return (thrust * burnTime) / mass;
    }

    void printInfo() {
        cout << "Тяга: " << thrust << " Н, время: " << burnTime
             << " с, масса: " << mass << " кг, dV: " << getDeltaV() << " м/с\n";
    }
};

int main() {
    setlocale(LC_ALL, "Russian");
    RocketStage s1(5000, 10, 1000);
    RocketStage s2(7000, 8, 900);
    RocketStage s3(9000, 6, 800);

    double dv = s1.getDeltaV() + s2.getDeltaV() + s3.getDeltaV();
    cout << fixed << setprecision(2);
    cout << "Итоговая скорость ракеты: " << dv << " м/с\n";
    return 0;
}
