#include <iostream>
#include <cmath>
#include <locale.h>

using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");
    const double g = 9.81;
    double m = 10000.0, L = 110000.0, h = 1000.0;
    double Tmin, Tmax, dT;

    cout << "Введите Tmin, Tmax и шаг dT (Н): ";
    cin >> Tmin >> Tmax >> dT;

    double best_T = -1, min_t = 1e9;

    for (double T = Tmin; T <= Tmax; T += dT) {
        double ay = (L - m * g + 0.2 * T) / m;
        if (ay > 0) {
            double t = sqrt(2.0 * h / ay);
            cout << "T = " << T << " Н -> ay = " << ay << " м/с^2, t = " << t << " с\n";
            if (t < min_t) {
                min_t = t;
                best_T = T;
            }
        }
    }

    if (best_T >= 0) {
        cout << "\nОптимальная тяга: " << best_T << " Н, минимальное время: " << min_t << " с\n";
    } else {
        cout << "\nНабор высоты невозможен ни при одной тяге\n";
    }

    return 0;
}
