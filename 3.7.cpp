#include <iostream>
#include <vector>
#include <algorithm>
#include <locale.h>

using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");
    vector<double> t = {0.0, 1.0, 2.0, 3.0, 4.0, 5.0, 6.0};
    vector<double> h = {10.0, 45.1, 80.4, 105.9, 121.6, 50.0, -1.5};

    auto it = find_if(h.begin(), h.end(), [](double val) {
        return val <= 0.0;
    });

    if (it == h.end()) {
        cout << "Падения не было в диапазоне\n";
    } else {
        size_t idx = distance(h.begin(), it);
        cout << "Момент падения: t = " << t[idx] << " с, высота = " << h[idx] << " м\n";
    }

    return 0;
}
