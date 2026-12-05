#include <iostream>
#include <string>
#include <cmath>
#include <sstream>
#include <iomanip>
#include <windows.h>

using namespace std;

const double PI = 3.14159265358979323846;

class Angle {
private:
    int degrees;
    int minutes;

    static const int MIN_IN_CIRCLE = 360 * 60;

    long totalMinutes() const { return static_cast<long>(degrees) * 60 + minutes; }

    void setFromTotal(long total) {
        long d = total / 60;
        long m = total % 60;
        if (m < 0) { m += 60; d -= 1; }
        degrees = static_cast<int>(d);
        minutes = static_cast<int>(m);
    }

public:
    Angle() : degrees(0), minutes(0) {
        cout << "Конструктор за замовчуванням: " << toString() << endl;
    }

    Angle(int deg, int min) {
        setFromTotal(static_cast<long>(deg) * 60 + min);
        cout << "Конструктор з параметрами: " << toString() << endl;
    }

    explicit Angle(double decimalDegrees) {
        setFromTotal(static_cast<long>(round(decimalDegrees * 60.0)));
        cout << "Конструктор з дійсного числа: " << toString() << endl;
    }

    Angle(const string& str) {
        int d = 0, m = 0;
        char sep;
        istringstream is(str);
        is >> d >> sep >> m;
        setFromTotal(static_cast<long>(d) * 60 + m);
        cout << "Конструктор з рядка: " << toString() << endl;
    }

    Angle(const Angle& other) : degrees(other.degrees), minutes(other.minutes) {
        cout << "Конструктор копіювання: " << toString() << endl;
    }

    ~Angle() {
        cout << "Деструктор: " << toString() << endl;
    }

    void Init(int deg, int min) {
        setFromTotal(static_cast<long>(deg) * 60 + min);
    }

    void Read() {
        int d, m;
        cout << "Введіть градуси: ";
        cin >> d;
        cout << "Введіть хвилини: ";
        cin >> m;
        Init(d, m);
    }

    void Display() const {
        cout << toString() << endl;
    }

    string toString() const {
        ostringstream os;
        os << degrees << " град " << setw(2) << setfill('0') << minutes << " хв";
        return os.str();
    }

    double toRadians() const {
        return totalMinutes() / 60.0 * PI / 180.0;
    }

    void normalize() {
        long t = totalMinutes() % MIN_IN_CIRCLE;
        if (t < 0) t += MIN_IN_CIRCLE;
        setFromTotal(t);
    }

    void increase(int deg, int min) {
        setFromTotal(totalMinutes() + static_cast<long>(deg) * 60 + min);
    }

    void decrease(int deg, int min) {
        setFromTotal(totalMinutes() - static_cast<long>(deg) * 60 - min);
    }

    double sine() const {
        return sin(toRadians());
    }

    int compare(const Angle& other) const {
        long x = totalMinutes() % MIN_IN_CIRCLE;
        long y = other.totalMinutes() % MIN_IN_CIRCLE;
        if (x < 0) x += MIN_IN_CIRCLE;
        if (y < 0) y += MIN_IN_CIRCLE;
        if (x < y) return -1;
        if (x > y) return 1;
        return 0;
    }

    bool equ(const Angle& other) const { return compare(other) == 0; }
    bool greater(const Angle& other) const { return compare(other) > 0; }
    bool less(const Angle& other) const { return compare(other) < 0; }

    int getDegrees() const { return degrees; }
    int getMinutes() const { return minutes; }
};

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    cout << "--- Створення об'єктів ---" << endl;
    Angle a;
    Angle b(390, 75);
    Angle c(45.5);
    Angle d("120:30");
    Angle e(b);

    cout << endl << "--- Робота з об'єктами ---" << endl;
    cout << "a = " << a.toString() << endl;
    cout << "b = " << b.toString() << endl;
    cout << "c = " << c.toString() << endl;
    cout << "d = " << d.toString() << endl;
    cout << "e = " << e.toString() << endl;

    b.normalize();
    cout << "b після приведення до 0..360: " << b.toString() << endl;
    cout << "b у радіанах: " << b.toRadians() << endl;
    cout << "sin(c) = " << c.sine() << endl;

    c.increase(10, 50);
    cout << "c + 10 град 50 хв = " << c.toString() << endl;

    d.decrease(100, 30);
    cout << "d - 100 град 30 хв = " << d.toString() << endl;

    if (b.equ(e)) cout << "b == e" << endl;
    else if (b.greater(e)) cout << "b > e" << endl;
    else cout << "b < e" << endl;

    cout << endl << "--- Об'єкт у локальній області видимості ---" << endl;
    {
        Angle temp(30, 0);
        cout << "sin(temp) = " << temp.sine() << endl;
    }

    cout << endl << "--- Динамічний об'єкт ---" << endl;
    Angle* p = new Angle(60, 15);
    p->Display();
    delete p;

    cout << endl << "--- Завершення main ---" << endl;
    return 0;
}