#include <iostream>
#include <vector>
#include <algorithm>
#include <locale.h>

using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");
    vector<double> temp = {25.0, -150.0, 80.5, 250.0, 120.0, -105.0, 190.0};

    auto it = remove_if(temp.begin(), temp.end(), [](double x) {
        return x < -100.0 || x > 200.0;
    });
    temp.erase(it, temp.end());

    cout << "Очищенные показания: ";
    for (double x : temp) cout << x << " ";
    cout << "\n";

    return 0;
}
