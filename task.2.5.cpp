#include <iostream>
#include <cmath>
#include <locale.h>

using namespace std;

struct Plane {
    double m, S, T, CL, CD;
};

int main() {
    setlocale(LC_ALL, "Russian");
    const double g = 9.81;
    double rho = 1.225, V = 200.0, h;

    cout << "Введите высоту набора h (м): ";
    cin >> h;

    Plane p[3];
    for (int i = 0; i < 3; i++) {
        cout << "\nСамолет " << i + 1 << " (m, S, T, CL, CD): ";
        cin >> p[i].m >> p[i].S >> p[i].T >> p[i].CL >> p[i].CD;
    }

    int best = -1;
    double min_t = 1e9;

    for (int i = 0; i < 3; i++) {
        double L = 0.5 * rho * V * V * p[i].S * p[i].CL;
        double D = 0.5 * rho * V * V * p[i].S * p[i].CD;
        double a = (p[i].T - D) / p[i].m;
        double ay = (L - p[i].m * g) / p[i].m;

        cout << "\nСамолет " << i + 1 << ": L = " << L << " Н, D = " << D
             << " Н, a = " << a << " м/с^2, ay = " << ay << " м/с^2\n";

        if (ay > 0) {
            double t = sqrt(2.0 * h / ay);
            cout << "Время набора высоты: " << t << " с\n";
            if (t < min_t) {
                min_t = t;
                best = i;
            }
        } else {
            cout << "Набор высоты невозможен (ay <= 0)\n";
        }
    }

    if (best != -1) {
        cout << "\nБыстрее всех высоту наберет самолет " << best + 1 << " (" << min_t << " с)\n";
    }

    return 0;
}
