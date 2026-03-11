#include "Triangle.h"
#include <iostream>
#include <sstream>
#include <cmath>

using namespace std;

const double PI = 3.14159265358979323846;

// ==========================================
// Реалізація методів вкладеного класу Triad
// ==========================================

void Triangle::Triad::Init(double a, double b, double c) {
    setA(a);
    setB(b);
    setC(c);
}

void Triangle::Triad::Read() {
    double x, y, z;
    cout << "Введіть три сторони (через пробіл): ";
    cin >> x >> y >> z;
    Init(x, y, z);
}

void Triangle::Triad::Display() const {
    cout << toString() << endl;
}

string Triangle::Triad::toString() const {
    stringstream sout;
    sout << "(" << a << ", " << b << ", " << c << ")";
    return sout.str();
}

double Triangle::Triad::Sum() const {
    return a + b + c;
}

// ==========================================
// Реалізація методів класу-контейнера Triangle
// ==========================================

bool Triangle::setSides(Triangle::Triad s) {
    double a = s.getA();
    double b = s.getB();
    double c = s.getC();

    // Перевірка на додатність та нерівність трикутника
    if (a > 0 && b > 0 && c > 0 && (a + b > c) && (a + c > b) && (b + c > a)) {
        sides = s;
        return true;
    }
    else {
        cout << "[Помилка] Трикутник з такими сторонами не існує!" << endl;
        return false;
    }
}

void Triangle::Init(Triangle::Triad s) {
    // Якщо передано некоректні дані, ініціалізуємо базовим правильним трикутником
    if (!setSides(s)) {
        cout << "-> Встановлено трикутник за замовчуванням: (3, 4, 5)" << endl;
        Triangle::Triad defaultTriad;
        defaultTriad.Init(3, 4, 5);
        sides = defaultTriad;
    }
}

void Triangle::Read() {
    Triangle::Triad temp;
    bool isValid = false;
    cout << "\n--- Введення сторін трикутника ---" << endl;
    do {
        temp.Read(); // Делегування
        isValid = setSides(temp);
        if (!isValid) {
            cout << "Спробуйте ще раз.\n";
        }
    } while (!isValid);
}

void Triangle::Display() const {
    cout << toString() << endl;
}

string Triangle::toString() const {
    stringstream sout;
    sout << "Сторони трикутника: " << sides.toString();
    return sout.str();
}

// Кут навпроти сторони A 
double Triangle::AngleA() const {
    double a = sides.getA(), b = sides.getB(), c = sides.getC();
    return acos((b * b + c * c - a * a) / (2 * b * c)) * (180.0 / PI);
}

// Кут навпроти сторони B
double Triangle::AngleB() const {
    double a = sides.getA(), b = sides.getB(), c = sides.getC();
    return acos((a * a + c * c - b * b) / (2 * a * c)) * (180.0 / PI);
}

// Кут навпроти сторони C
double Triangle::AngleC() const {
    double a = sides.getA(), b = sides.getB(), c = sides.getC();
    return acos((a * a + b * b - c * c) / (2 * a * b)) * (180.0 / PI);
}

// Площа за формулою Герона
double Triangle::Area() const {
    double p = sides.Sum() / 2.0;
    double a = sides.getA(), b = sides.getB(), c = sides.getC();
    return sqrt(p * (p - a) * (p - b) * (p - c));
}