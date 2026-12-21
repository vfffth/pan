#include <iostream>
#include <vector>
#include <iomanip>
#include <locale.h>

using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");
    double v0 = 50.0, g = 9.8, dt = 1.0, tm = 10.0;
    vector<double> t, v;

    for (double cur = 0.0; cur <= tm; cur += dt) {
        double vel = v0 - g * cur;
        t.push_back(cur);
        v.push_back(vel);
    }

    cout << setw(10) << "t (с)" << setw(15) << "v (м/с)\n";
    cout << fixed << setprecision(2);
    for (size_t i = 0; i < t.size(); ++i) {
        cout << setw(10) << t[i] << setw(15) << v[i] << "\n";
    }

    return 0;
}
