#include <iostream>
#include <locale.h>

using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");
    const double g = 9.81;
    double m, T, L, D;

    cout << "Введите массу m (кг), тягу T (Н), подъемную силу L (Н) и сопротивление D (Н): ";
    cin >> m >> T >> L >> D;

    double a = (T - D) / m;
    double ay = (L - m * g) / m;

    cout << "Ускорение по направлению движения a = " << a << " м/с^2\n";
    cout << "Вертикальное ускорение ay = " << ay << " м/с^2\n";

    if (ay > 0.5) {
        cout << "Режим полета: набор высоты\n";
    } else if (ay >= 0.0 && ay <= 0.5) {
        cout << "Режим полета: горизонтальный полет\n";
    } else {
        cout << "Режим полета: снижение\n";
    }

    return 0;
}
