#include <iostream>
#include <vector>
#include <algorithm>
#include <locale.h>

using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");
    vector<double> t = {0.0, 1.0, 2.0, 3.0, 4.0, 5.0, 6.0};
    vector<double> h = {0.0, 45.1, 80.4, 105.9, 121.6, 127.5, -1.5};

    // Начинаем с begin() + 1, чтобы не принять старт с h=0 за падение
    auto it = find_if(h.begin() + 1, h.end(), [](double x) {
        return x <= 0.0;
    });

    if (it == h.end()) {
        cout << "Падения не было в диапазоне\n";
    } else {
        size_t i = distance(h.begin(), it);
        cout << "Момент падения: t = " << t[i] << " с, h = " << h[i] << " м\n";
    }

    return 0;
}
