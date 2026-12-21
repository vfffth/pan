#include <iostream>
#include <vector>
#include <iomanip>
#include <locale.h>

using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");
    vector<double> h = {10.0, 15.2, 19.8, 35.0, 29.5, 34.8, 40.1};
    size_t n = h.size();
    vector<double> sm(n);

    if (n > 0) sm[0] = h[0];
    if (n > 1) sm[n - 1] = h[n - 1];

    for (size_t i = 1; i + 1 < n; ++i) {
        sm[i] = (h[i - 1] + h[i] + h[i + 1]) / 3.0;
    }

    cout << setw(12) << "Исходная" << setw(15) << "Сглаженная\n";
    cout << fixed << setprecision(2);
    for (size_t i = 0; i < n; ++i) {
        cout << setw(12) << h[i] << setw(15) << sm[i] << "\n";
    }

    return 0;
}
