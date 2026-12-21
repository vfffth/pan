#include <iostream>
#include <vector>
#include <numeric>
#include <iomanip>
#include <locale.h>

using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");
    double v0 = 50.0, g = 9.8, dt = 1.0, tm = 10.0;
    vector<double> v;

    for (double t = 0.0; t <= tm; t += dt) {
        v.push_back(v0 - g * t);
    }

    if (v.empty()) {
        cout << "Вектор скоростей пуст\n";
        return 0;
    }

    double sum = accumulate(v.begin(), v.end(), 0.0);
    double avg = sum / v.size();

    cout << fixed << setprecision(2);
    cout << "Средняя скорость: " << avg << " м/с\n";

    return 0;
}
