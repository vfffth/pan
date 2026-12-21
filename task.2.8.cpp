#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>
#include <locale.h>

using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");
    vector<double> t1 = {0, 1, 2, 3, 4, 5};
    vector<double> h1 = {0, 40, 70, 90, 50, -5};

    vector<double> t2 = {0, 1, 2, 3, 4, 5, 6};
    vector<double> h2 = {0, 50, 95, 110, 85, 30, -10};

    auto it1 = max_element(h1.begin(), h1.end());
    size_t i1 = distance(h1.begin(), it1);
    double mx1 = *it1, tm1 = t1[i1];

    auto it2 = max_element(h2.begin(), h2.end());
    size_t i2 = distance(h2.begin(), it2);
    double mx2 = *it2, tm2 = t2[i2];

    auto f1 = find_if(h1.begin() + 1, h1.end(), [](double x) { return x <= 0.0; });
    auto f2 = find_if(h2.begin() + 1, h2.end(), [](double x) { return x <= 0.0; });

    double tf1 = (f1 != h1.end()) ? t1[distance(h1.begin(), f1)] : -1.0;
    double tf2 = (f2 != h2.end()) ? t2[distance(h2.begin(), f2)] : -1.0;

    cout << "Ракета | max_h | t_max | t_fall\n";
    cout << "   1   | " << setw(5) << mx1 << " | " << setw(5) << tm1 << " | " << tf1 << "\n";
    cout << "   2   | " << setw(5) << mx2 << " | " << setw(5) << tm2 << " | " << tf2 << "\n\n";

    cout << (mx1 > mx2 ? "Выше: Ракета 1\n" : "Выше: Ракета 2\n");
    if (tf1 < 0 || tf2 < 0) {
        cout << "Одна из ракет ещё в воздухе\n";
    } else {
        cout << (tf1 > tf2 ? "Дольше в воздухе: Ракета 1\n" : "Дольше в воздухе: Ракета 2\n");
    }

    return 0;
}
