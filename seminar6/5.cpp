#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>
#include <locale.h>

using namespace std;

struct Rule {
    string f;
    double mn, mx;
};

class DataValidator {
private:
    vector<Rule> rules;
    vector<string> rep;
    int tot = 0, ok = 0;

    bool check(const string& f, double val, double& mx_out) {
        for (const auto& r : rules) {
            if (r.f == f) {
                mx_out = r.mx;
                return val >= r.mn && val <= r.mx;
            }
        }
        return true;
    }

public:
    void addValidationRule(const string& f, double mn, double mx) {
        rules.push_back({f, mn, mx});
    }

    bool validateCoordinates(double x, double y, double z) {
        tot++;
        double mx = 0;
        if (!check("z", z, mx)) {
            rep.push_back("Координаты: ОШИБКА - высота " + to_string(z) + " превышает максимум " + to_string(mx));
            return false;
        }
        ok++;
        rep.push_back("Координаты: ОК");
        return true;
    }

    bool validateSpeed(double v) {
        tot++;
        double mx = 0;
        if (!check("speed", v, mx)) {
            rep.push_back("Скорость: ОШИБКА - скорость " + to_string(v) + " превышает максимум " + to_string(mx));
            return false;
        }
        ok++;
        rep.push_back("Скорость: ОК");
        return true;
    }

    bool validateAcceleration(double a) {
        tot++;
        double mx = 0;
        if (!check("accel", a, mx)) {
            rep.push_back("Ускорение: ОШИБКА - ускорение " + to_string(a) + " превышает максимум " + to_string(mx));
            return false;
        }
        ok++;
        rep.push_back("Ускорение: ОК");
        return true;
    }

    double getValidationScore() {
        return (tot == 0) ? 0.0 : (100.0 * ok / tot);
    }

    void generateValidationReport() {
        ofstream fout("validation_report.txt");
        fout << "Отчет валидации:\n";
        for (const auto& s : rep) {
            fout << s << "\n";
        }
        fout << fixed << setprecision(0);
        fout << "Общий результат: " << getValidationScore() << "% данных валидны\n";
        fout.close();
    }
};

int main() {
    setlocale(LC_ALL, "Russian");
    DataValidator dv;
    dv.addValidationRule("z", 0.0, 5000.0);
    dv.addValidationRule("speed", 0.0, 300.0);
    dv.addValidationRule("accel", 0.0, 20.0);

    dv.validateCoordinates(5000.5, 3000.2, 10000.0);
    dv.validateSpeed(350.0);
    dv.validateAcceleration(25.0);

    dv.generateValidationReport();
    cout << "Отчет сохранен в validation_report.txt\n";
    return 0;
}
