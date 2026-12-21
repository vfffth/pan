#include <iostream>
#include <locale.h>

using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");
    int N;
    double rho = 1.225, V = 200.0;

    cout << "Введите количество самолетов N: ";
    cin >> N;

    int best = -1;
    double max_a = -1e9;

    for (int i = 0; i < N; i++) {
        double m, S, T, CL, CD;
        cout << "\nСамолет " << i + 1 << " (m, S, T, CL, CD): ";
        cin >> m >> S >> T >> CL >> CD;

        double L = 0.5 * rho * V * V * S * CL;
        double D = 0.5 * rho * V * V * S * CD;
        double a = (T - D) / m;

        cout << "Подъемная сила L = " << L << " Н, сопротивление D = " << D
             << " Н, ускорение a = " << a << " м/с^2\n";

        if (a > max_a) {
            max_a = a;
            best = i + 1;
        }
    }

    if (best != -1) {
        cout << "\nНаибольшее ускорение имеет самолет #" << best << " (" << max_a << " м/с^2)\n";
    }

    return 0;
}
