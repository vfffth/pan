#include <iostream>
#include <vector>
#include <algorithm>
#include <locale.h>

using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");
    vector<double> h = {0.0, 5.2, 12.4, 45.1, 8.9, 10.0, 3.0};

    auto it = remove_if(h.begin(), h.end(), [](double val) {
        return val < 10.0;
    });
    h.erase(it, h.end());

    cout << "Обновленный список высот: ";
    for (double val : h) {
        cout << val << " ";
    }
    cout << "\n";

    return 0;
}
