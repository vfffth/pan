#include <iostream>
#include <cmath>
#include <locale.h>

using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");
    double ay, h;

    cout << "Введите вертикальное ускорение ay (м/с^2): ";
    cin >> ay;
    cout << "Введите высоту h (м): ";
    cin >> h;

    if (ay <= 0 || h <= 0) {
        cout << "Ошибка: ускорение и высота должны быть больше 0!\n";
        return 1;
    }

    double t = sqrt(2.0 * h / ay);
    cout << "Время набора высоты t = " << t << " с\n";

    return 0;
}
