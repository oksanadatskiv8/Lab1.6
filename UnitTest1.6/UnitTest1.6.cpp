#include "pch.h"
#include "CppUnitTest.h"

// ПРАВИЛЬНІ ПІДКЛЮЧЕННЯ:
#include "../Lab1.6/Triangle.h"
#include "../Lab1.6/Triangle.cpp" 
// УВАГА: main.cpp підключати КАТЕГОРИЧНО НЕ МОЖНА!

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace Lab16Tests
{
    // === Тести для вкладеного класу Triangle::Triad ===
    TEST_CLASS(NestedTriadTests)
    {
    public:
        TEST_METHOD(TestInitAndSum)
        {
            Triangle::Triad t;
            t.Init(1.5, 2.5, 3.0);

            // Перевіряємо, чи правильно записалися значення
            Assert::AreEqual(1.5, t.getA());
            Assert::AreEqual(2.5, t.getB());
            Assert::AreEqual(3.0, t.getC());

            // Перевіряємо метод суми (1.5 + 2.5 + 3.0 = 7.0)
            Assert::AreEqual(7.0, t.Sum());
        }
    };

    // === Тести для класу-контейнера Triangle ===
    TEST_CLASS(TriangleTests)
    {
    public:
        TEST_METHOD(TestValidTriangleSetSides)
        {
            Triangle tr;
            Triangle::Triad validSides;
            validSides.Init(3.0, 4.0, 5.0); // Коректний (єгипетський) трикутник

            // Метод setSides має повернути true, бо трикутник існує
            Assert::IsTrue(tr.setSides(validSides));

            // Перевіряємо, чи дійсно дані збереглися в контейнері
            Assert::AreEqual(3.0, tr.getSides().getA());
            Assert::AreEqual(4.0, tr.getSides().getB());
            Assert::AreEqual(5.0, tr.getSides().getC());
        }

        TEST_METHOD(TestInvalidTriangleSetSides)
        {
            Triangle tr;
            Triangle::Triad invalidSides;

            // Трикутник зі сторонами 1, 2, 10 не існує (1 + 2 < 10)
            invalidSides.Init(1.0, 2.0, 10.0);

            // Метод має відхилити такі значення і повернути false
            Assert::IsFalse(tr.setSides(invalidSides));

            // Перевіряємо метод Init із некоректними даними 
            // Згідно з логікою, він має встановити значення за замовчуванням (3, 4, 5)
            tr.Init(invalidSides);
            Assert::AreEqual(3.0, tr.getSides().getA());
            Assert::AreEqual(4.0, tr.getSides().getB());
            Assert::AreEqual(5.0, tr.getSides().getC());
        }

        TEST_METHOD(TestAreaCalculation)
        {
            Triangle tr;
            Triangle::Triad sides;
            sides.Init(3.0, 4.0, 5.0); // Прямокутний трикутник
            tr.Init(sides);

            // Площа прямокутного трикутника зі сторонами 3 і 4 дорівнює 0.5 * 3 * 4 = 6.0
            // Використовуємо третій параметр (похибку 0.0001) для порівняння double
            Assert::AreEqual(6.0, tr.Area(), 0.0001);
        }

        TEST_METHOD(TestAnglesCalculation)
        {
            Triangle tr;
            Triangle::Triad sides;

            // Тест 1: Рівносторонній трикутник
            sides.Init(5.0, 5.0, 5.0);
            tr.Init(sides);

            // Всі кути мають бути по 60 градусів
            Assert::AreEqual(60.0, tr.AngleA(), 0.0001);
            Assert::AreEqual(60.0, tr.AngleB(), 0.0001);
            Assert::AreEqual(60.0, tr.AngleC(), 0.0001);

            // Тест 2: Прямокутний трикутник 3-4-5
            Triangle::Triad sides2;
            sides2.Init(3.0, 4.0, 5.0);
            tr.Init(sides2);

            // Кут навпроти гіпотенузи 5 (сторона C) має бути рівно 90 градусів
            Assert::AreEqual(90.0, tr.AngleC(), 0.0001);
        }
    };
}