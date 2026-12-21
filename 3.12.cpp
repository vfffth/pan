#include <iostream>
#include <vector>
#include <algorithm>
#include <locale.h>

using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");
    vector<double> a = {9.8, 0.0, 12.5, 0.0, 0.0, 15.1, 8.4, 0.0};

    int cnt = count(a.begin(), a.end(), 0.0);
    cout << "Количество нулевых показаний: " << cnt << "\n";

    return 0;
}
