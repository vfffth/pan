#include <iostream>
#include <cmath>
#include <locale.h>

using namespace std;

struct Aircraft {
    int id;
    double m, T, CL, CD, ay, t;
};

int main() {
    setlocale(LC_ALL, "Russian");
    const int N = 3;
    const double g = 9.81;
    double rho = 1.225, V = 200.0, S = 50.0, h = 1000.0;

    Aircraft a[N] = {
        {1, 10000, 50000, 0.7, 0.03, 0, 0},
        {2, 12000, 65000, 0.9, 0.04, 0, 0},
        {3, 9000,  45000, 0.6, 0.025, 0, 0}
    };

    for (int i = 0; i < N; i++) {
        double L = 0.5 * rho * V * V * S * a[i].CL;
        a[i].ay = (L - a[i].m * g) / a[i].m;
        a[i].t = (a[i].ay > 0) ? sqrt(2.0 * h / a[i].ay) : 1e9;
    }

    for (int i = 0; i < N - 1; i++) {
        for (int j = 0; j < N - i - 1; j++) {
            if (a[j].t > a[j + 1].t) {
                Aircraft tmp = a[j];
                a[j] = a[j + 1];
                a[j + 1] = tmp;
            }
        }
    }

    cout << "Самолеты, отсортированные по времени набора высоты " << h << " м:\n";
    for (int i = 0; i < N; i++) {
        cout << "Самолет #" << a[i].id << ": ay = " << a[i].ay << " м/с^2, ";
        if (a[i].ay > 0) cout << "t = " << a[i].t << " с\n";
        else cout << "набор высоты невозможен\n";
    }

    return 0;
}
