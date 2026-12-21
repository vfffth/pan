#include <iostream>
#include <vector>
#include <algorithm>
#include <locale.h>

using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");
    vector<double> h = {0.0, 5.2, 12.4, 45.1, 8.9, 10.0, 3.0};

    auto it = remove_if(h.begin(), h.end(), [](double x) {
        return x < 10.0;
    });
    h.erase(it, h.end());

    if (h.empty()) {
        cout << "Все точки удалены\n";
    } else {
        cout << "Оставшиеся высоты: ";
        for (double x : h) cout << x << " ";
        cout << "\n";
    }

    return 0;
}
