#include <iostream>
#include <iomanip>
#include <locale.h>

using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");
    const int N = 5;
    double V[N] = {150.0, 180.0, 210.0, 240.0, 270.0};
    double rho[N] = {1.225, 1.112, 1.007, 0.909, 0.819};
    double S = 50.0, CL = 0.6;

    cout << setw(6) << "Шаг" << setw(12) << "Скорость"
         << setw(12) << "Плотность" << setw(18) << "Подъемная сила\n";
    cout << fixed << setprecision(2);

    for (int i = 0; i < N; i++) {
        double L = 0.5 * rho[i] * V[i] * V[i] * S * CL;
        cout << setw(6) << i + 1 << setw(12) << V[i]
             << setw(12) << rho[i] << setw(18) << L << "\n";
    }

    return 0;
}
