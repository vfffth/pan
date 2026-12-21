#include <iostream>
#include <vector>
#include <algorithm>
#include <locale.h>

using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");
    vector<double> x = {120.5, 50.0, 80.2, 50.0, 200.0, 120.5, 10.0};

    sort(x.begin(), x.end());
    auto it = unique(x.begin(), x.end());
    x.erase(it, x.end());

    cout << "Уникальные координаты: ";
    for (double v : x) cout << v << " ";
    cout << "\n";

    return 0;
}
