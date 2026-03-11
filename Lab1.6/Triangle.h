#pragma once
#include <string>

class Triangle {
public:
    // Вкладений клас Triad
    class Triad {
    private:
        double a;
        double b;
        double c;

    public:
        // Константні методи зчитування (гетери)
        double getA() const { return a; }
        double getB() const { return b; }
        double getC() const { return c; }

        // Методи запису (сетери)
        void setA(double value) { a = value; }
        void setB(double value) { b = value; }
        void setC(double value) { c = value; }

        void Init(double a, double b, double c);
        void Read();
        void Display() const;
        std::string toString() const;

        double Sum() const;
    };

private:
    Triad sides; // Поле-контейнер типу вкладеного класу

public:
    // Гетер
    Triangle::Triad getSides() const { return sides; }

    // Сетер з жорсткою перевіркою коректності
    bool setSides(Triangle::Triad s);

    // Обов'язкові методи
    void Init(Triangle::Triad s);
    void Read();
    void Display() const;
    std::string toString() const;

    // Специфічні методи
    double AngleA() const;
    double AngleB() const;
    double AngleC() const;
    double Area() const;
};
