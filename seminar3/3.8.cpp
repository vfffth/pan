#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>
#include <locale.h>

using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");
    vector<double> t1 = {0, 1, 2, 3, 4, 5};
    vector<double> h1 = {10, 40, 70, 90, 50, -5};

    vector<double> t2 = {0, 1, 2, 3, 4, 5, 6};
    vector<double> h2 = {10, 50, 95, 110, 85, 30, -10};

    auto it1 = max_element(h1.begin(), h1.end());
    size_t idx1 = distance(h1.begin(), it1);
    double max1 = *it1, tm1 = t1[idx1];

    auto it2 = max_element(h2.begin(), h2.end());
    size_t idx2 = distance(h2.begin(), it2);
    double max2 = *it2, tm2 = t2[idx2];

    auto f1 = find_if(h1.begin(), h1.end(), [](double v) { return v <= 0.0; });
    auto f2 = find_if(h2.begin(), h2.end(), [](double v) { return v <= 0.0; });

    double tf1 = (f1 != h1.end()) ? t1[distance(h1.begin(), f1)] : -1.0;
    double tf2 = (f2 != h2.end()) ? t2[distance(h2.begin(), f2)] : -1.0;

    cout << setw(8) << "Ракета" << setw(12) << "max_height"
         << setw(14) << "time_of_max" << setw(15) << "time_of_fall\n";
    cout << fixed << setprecision(1);
    cout << setw(8) << 1 << setw(12) << max1 << setw(14) << tm1 << setw(15) << tf1 << "\n";
    cout << setw(8) << 2 << setw(12) << max2 << setw(14) << tm2 << setw(15) << tf2 << "\n\n";

    if (max1 > max2) cout << "Выше поднялась: Ракета 1\n";
    else cout << "Выше поднялась: Ракета 2\n";

    if (tf1 < 0 || tf2 < 0) {
        cout << "Одна из ракет все еще в воздухе\n";
    } else if (tf1 > tf2) {
        cout << "Дольше в воздухе: Ракета 1\n";
    } else {
        cout << "Дольше в воздухе: Ракета 2\n";
    }

    return 0;
}
