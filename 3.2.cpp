#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>
#include <locale.h>

using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");
    double v0 = 50.0, g = 9.8, dt = 1.0;
    vector<double> t, h;

    for (double cur = 0.0; ; cur += dt) {
        double val = v0 * cur - 0.5 * g * cur * cur;
        if (val < 0) break;
        t.push_back(cur);
        h.push_back(val);
    }

    if (h.empty()) {
        cout << "Данных нет\n";
        return 0;
    }

    auto it = max_element(h.begin(), h.end());
    size_t idx = distance(h.begin(), it);

    cout << fixed << setprecision(2);
    cout << "Максимальная высота: " << h[idx] << " м в момент времени t = " << t[idx] << " с\n";

    return 0;
}
