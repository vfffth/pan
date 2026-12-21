#include <iostream>
#include <vector>
#include <numeric>
#include <cmath>
#include <locale.h>

using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");
    vector<double> y = {0.0, 15.0, 35.0, 50.0, 40.0, 20.0, 0.0};
    vector<double> d(y.size());

    adjacent_difference(y.begin(), y.end(), d.begin());

    double path = accumulate(d.begin() + 1, d.end(), 0.0, [](double s, double v) {
        return s + abs(v);
    });

    cout << "Суммарный путь: " << path << " м\n";

    return 0;
}
