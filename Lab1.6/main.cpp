#include <iostream>
#include <Windows.h>
#include "Triangle.h"

using namespace std;

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    cout << "=== Демонстрація роботи зі звичайним об'єктом ===" << endl;
    Triangle tr;
    tr.Read(); // Ввід із жорстким контролем коректності
    tr.Display();
    cout << "Периметр трикутника: " << tr.getSides().Sum() << endl;
    cout << "Площа трикутника: " << tr.Area() << endl;
    cout << "Кут A: " << tr.AngleA() << " град." << endl;
    cout << "Кут B: " << tr.AngleB() << " град." << endl;
    cout << "Кут C: " << tr.AngleC() << " град." << endl;

    cout << "\n=== Демонстрація створення масиву об'єктів ===" << endl;
    const int N = 2;
    Triangle triangles[N];
    for (int i = 0; i < N; i++) {
        cout << "\nІніціалізація трикутника #" << i + 1 << ":";
        triangles[i].Read();
    }

    cout << "\nВивід масиву:" << endl;
    for (int i = 0; i < N; i++) {
        cout << i + 1 << ". ";
        triangles[i].Display();
    }

    cout << "\n=== Демонстрація динамічного створення об'єкта ===" << endl;
    // Створюємо об'єкт вкладеного класу Triad
    Triangle::Triad myTriad;
    myTriad.Init(6.0, 8.0, 10.0); // Єгипетський трикутник (прямокутний)

    // Динамічний об'єкт-контейнер
    Triangle* dynTr = new Triangle();
    dynTr->Init(myTriad); // Ініціалізуємо його готовим об'єктом Triad

    cout << "Динамічний об'єкт ініціалізовано: " << dynTr->toString() << endl;
    cout << "Площа: " << dynTr->Area() << endl;

    // Перевірка некоректної ініціалізації динамічного об'єкта
    cout << "\nСпроба ініціалізувати некоректними значеннями:" << endl;
    Triangle::Triad badTriad;
    badTriad.Init(1, 2, 10);
    dynTr->Init(badTriad);
    dynTr->Display();

    delete dynTr; // Очищення виділеної пам'яті

    return 0;
}