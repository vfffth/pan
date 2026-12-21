#include <iostream>
#include <vector>
#include <iomanip>
#include <locale.h>

using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");
    vector<double> h = {10.0, 15.2, 19.8, 35.0, 29.5, 34.8, 40.1};
    size_t n = h.size();
    vector<double> s(n);

    if (n > 0) s[0] = h[0];
    if (n > 1) s[n - 1] = h[n - 1];

    for (size_t i = 1; i + 1 < n; ++i) {
        s[i] = (h[i - 1] + h[i] + h[i + 1]) / 3.0;
    }

    cout << setw(10) << "Исходная" << setw(14) << "Сглаженная\n";
    cout << fixed << setprecision(2);
    for (size_t i = 0; i < n; ++i) {
        cout << setw(10) << h[i] << setw(14) << s[i] << "\n";
    }

    return 0;
}
