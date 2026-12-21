#include <iostream>
#include <vector>
#include <iomanip>
#include <locale.h>

using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");
    double v0 = 50.0, g = 9.8, dt = 1.0;

    if (v0 <= 0) {
        cout << "Предупреждение: начальная скорость должна быть больше 0!\n";
        return 1;
    }

    vector<double> t, h;
    t.reserve(static_cast<size_t>(v0 * 2 / g / dt) + 2);
    h.reserve(static_cast<size_t>(v0 * 2 / g / dt) + 2);

    for (double cur = 0.0; cur <= 1000.0; cur += dt) {
        double val = v0 * cur - 0.5 * g * cur * cur;
        if (val < 0) break;
        t.push_back(cur);
        h.push_back(val);
    }

    cout << setw(10) << "t (с)" << setw(15) << "h (м)\n";
    cout << fixed << setprecision(2);
    for (size_t i = 0; i < t.size(); ++i) {
        cout << setw(10) << t[i] << setw(15) << h[i] << "\n";
    }

    return 0;
}
