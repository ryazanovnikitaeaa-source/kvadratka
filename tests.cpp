// tests.cpp — набор простых тестов для проверки работы программы
// Тесты проверяют: BigFloat-арифметику, Parser и Solver.
// Используем assert() — если проверка провалится, программа остановится с ошибкой.

#include <iostream>
#include <cassert>
#include <string>
#include <cmath>
#include "BigFloat.hpp"
#include "Parser.hpp"
#include "Solver.hpp"

// -----------------------------------------------
// Вспомогательная функция для приближённого сравнения
// Нам нужно убедиться, что наше BigFloat-число близко к ожидаемому double-значению.
// Допуск — epsilon (обычно берём 1e-6 для 20 знаков точности).
// -----------------------------------------------
bool approximatelyEqual(const BigFloat& bigVal, double expected, double epsilon = 1e-6) {
    // Преобразуем BigFloat в double через строку
    std::string str = bigVal.toString();

    // Парсим строку в double стандартными средствами C++
    double actual = std::stod(str);

    return std::abs(actual - expected) < epsilon;
}

// -----------------------------------------------
// ТЕСТЫ ДЛЯ BigFloat: базовая арифметика
// -----------------------------------------------

void testBigFloatAddition() {
    std::cout << "[Тест] BigFloat: сложение... ";

    // 1 + 2 = 3
    BigFloat a("1"), b("2");
    BigFloat result = a + b;
    assert(result.toString() == "3");

    // -5 + 3 = -2
    BigFloat c("-5"), d("3");
    result = c + d;
    assert(result.toString() == "-2");

    // 1.5 + 2.5 = 4
    BigFloat e("1.5"), f("2.5");
    result = e + f;
    assert(result.toString() == "4");

    // 0 + 0 = 0
    BigFloat zero1("0"), zero2("0");
    result = zero1 + zero2;
    assert(result.toString() == "0");

    std::cout << "OK\n";
}

void testBigFloatSubtraction() {
    std::cout << "[Тест] BigFloat: вычитание... ";

    // 5 - 3 = 2
    BigFloat a("5"), b("3");
    BigFloat result = a - b;
    assert(result.toString() == "2");

    // 3 - 5 = -2
    result = b - a;
    assert(result.toString() == "-2");

    // 1.5 - 0.5 = 1
    BigFloat c("1.5"), d("0.5");
    result = c - d;
    assert(result.toString() == "1");

    // 0 - 0 = 0
    BigFloat zero("0");
    result = zero - zero;
    assert(result.toString() == "0");

    std::cout << "OK\n";
}

void testBigFloatMultiplication() {
    std::cout << "[Тест] BigFloat: умножение... ";

    // 3 * 4 = 12
    BigFloat a("3"), b("4");
    BigFloat result = a * b;
    assert(result.toString() == "12");

    // -3 * 4 = -12
    BigFloat c("-3");
    result = c * b;
    assert(result.toString() == "-12");

    // -3 * -4 = 12
    BigFloat d("-4");
    result = c * d;
    assert(result.toString() == "12");

    // 1.5 * 2 = 3
    BigFloat e("1.5"), f("2");
    result = e * f;
    assert(result.toString() == "3");

    // 0 * 12345 = 0
    BigFloat zero("0"), big("12345");
    result = zero * big;
    assert(result.toString() == "0");

    std::cout << "OK\n";
}

void testBigFloatDivision() {
    std::cout << "[Тест] BigFloat: деление... ";

    // 10 / 2 = 5
    BigFloat a("10"), b("2");
    BigFloat result = BigFloat::divide(a, b, 10);
    assert(result.toString() == "5");

    // 1 / 4 = 0.25
    BigFloat c("1"), d("4");
    result = BigFloat::divide(c, d, 10);
    assert(result.toString() == "0.25");

    // 10 / 3 ≈ 3.333...
    BigFloat e("10"), f("3");
    result = BigFloat::divide(e, f, 5);
    // Проверяем первые 4 знака
    std::string str = result.toString();
    assert(str.find("3.33333") != std::string::npos || str.substr(0, 7) == "3.33333");

    std::cout << "OK\n";
}

void testBigFloatSqrt() {
    std::cout << "[Тест] BigFloat: квадратный корень... ";

    // sqrt(4) = 2
    BigFloat a("4");
    BigFloat result = BigFloat::sqrt(a);
    assert(approximatelyEqual(result, 2.0));

    // sqrt(9) = 3
    BigFloat b("9");
    result = BigFloat::sqrt(b);
    assert(approximatelyEqual(result, 3.0));

    // sqrt(2) ≈ 1.41421356...
    BigFloat c("2");
    result = BigFloat::sqrt(c);
    assert(approximatelyEqual(result, 1.41421356237, 1e-5));

    // sqrt(0) = 0
    BigFloat zero("0");
    result = BigFloat::sqrt(zero);
    assert(result.toString() == "0");

    std::cout << "OK\n";
}

// -----------------------------------------------
// ТЕСТЫ ДЛЯ Parser: валидация строк
// -----------------------------------------------

void testParserValidInputs() {
    std::cout << "[Тест] Parser: корректные строки... ";
    Parser parser;

    // Обычное целое число
    ParseResult r = parser.parse("42");
    assert(r.isValid);
    assert(r.value.toString() == "42");

    // Число с дробной частью
    r = parser.parse("3.14");
    assert(r.isValid);
    assert(r.value.toString() == "3.14");

    // Отрицательное число
    r = parser.parse("-2.5");
    assert(r.isValid);
    assert(r.value.toString() == "-2.5");

    // Ноль
    r = parser.parse("0");
    assert(r.isValid);

    // Число с плюсом
    r = parser.parse("+5");
    assert(r.isValid);
    assert(r.value.toString() == "5");

    // С пробелами по краям
    r = parser.parse("  3.14  ");
    assert(r.isValid);

    std::cout << "OK\n";
}

void testParserInvalidInputs() {
    std::cout << "[Тест] Parser: некорректные строки... ";
    Parser parser;

    // Пустая строка
    ParseResult r = parser.parse("");
    assert(!r.isValid);

    // Буква в строке
    r = parser.parse("3.1a4");
    assert(!r.isValid);

    // Две точки
    r = parser.parse("3.1.4");
    assert(!r.isValid);

    // Только знак
    r = parser.parse("-");
    assert(!r.isValid);

    // Знак в середине
    r = parser.parse("3-5");
    assert(!r.isValid);

    // Точка без цифры после
    r = parser.parse("3.");
    assert(!r.isValid);

    // Точка без цифры до
    r = parser.parse(".5");
    assert(!r.isValid);

    std::cout << "OK\n";
}

// -----------------------------------------------
// ТЕСТЫ ДЛЯ Solver: решение уравнений
// -----------------------------------------------

void testSolverTwoRoots() {
    std::cout << "[Тест] Solver: два корня (x^2 - 5x + 6 = 0 → x=2, x=3)... ";
    Solver solver;

    // x^2 - 5x + 6 = 0: корни x=2 и x=3
    BigFloat a("1"), b("-5"), c("6");
    SolverResult result = solver.solve(a, b, c);

    assert(result.type == SolverResult::TWO_ROOTS);
    // Один корень должен быть ≈ 3, другой ≈ 2
    bool ok = (approximatelyEqual(result.x1, 3.0) && approximatelyEqual(result.x2, 2.0)) ||
              (approximatelyEqual(result.x1, 2.0) && approximatelyEqual(result.x2, 3.0));
    assert(ok);

    std::cout << "OK\n";
}

void testSolverOneRoot() {
    std::cout << "[Тест] Solver: один корень (x^2 - 2x + 1 = 0 → x=1)... ";
    Solver solver;

    // x^2 - 2x + 1 = 0: D = 4 - 4 = 0, x = 1
    BigFloat a("1"), b("-2"), c("1");
    SolverResult result = solver.solve(a, b, c);

    assert(result.type == SolverResult::ONE_ROOT);
    assert(approximatelyEqual(result.x1, 1.0));

    std::cout << "OK\n";
}

void testSolverNoRoots() {
    std::cout << "[Тест] Solver: нет корней (x^2 + 1 = 0)... ";
    Solver solver;

    // x^2 + 0x + 1 = 0: D = 0 - 4 = -4 < 0
    BigFloat a("1"), b("0"), c("1");
    SolverResult result = solver.solve(a, b, c);

    assert(result.type == SolverResult::NO_REAL_ROOTS);

    std::cout << "OK\n";
}

void testSolverLinear() {
    std::cout << "[Тест] Solver: линейное уравнение (2x + 4 = 0 → x=-2)... ";
    Solver solver;

    // a=0, b=2, c=4: 2x + 4 = 0 → x = -2
    BigFloat a("0"), b("2"), c("4");
    SolverResult result = solver.solve(a, b, c);

    assert(result.type == SolverResult::LINEAR);
    assert(approximatelyEqual(result.x1, -2.0));

    std::cout << "OK\n";
}

void testSolverDegenerate() {
    std::cout << "[Тест] Solver: вырожденное уравнение (0x^2 + 0x + 5 = 0)... ";
    Solver solver;

    // a=0, b=0, c=5: нет решений
    BigFloat a("0"), b("0"), c("5");
    SolverResult result = solver.solve(a, b, c);

    assert(result.type == SolverResult::DEGENERATE);

    std::cout << "OK\n";
}

void testSolverWithDecimals() {
    std::cout << "[Тест] Solver: дробные коэффициенты (1.0x^2 - 2.5x + 1.0 = 0)... ";
    Solver solver;

    // x^2 - 2.5x + 1 = 0: D = 6.25 - 4 = 2.25, sqrt(D) = 1.5
    // x1 = (2.5 + 1.5) / 2 = 2.0, x2 = (2.5 - 1.5) / 2 = 0.5
    BigFloat a("1.0"), b("-2.5"), c("1.0");
    SolverResult result = solver.solve(a, b, c);

    assert(result.type == SolverResult::TWO_ROOTS);
    bool ok = (approximatelyEqual(result.x1, 2.0) && approximatelyEqual(result.x2, 0.5)) ||
              (approximatelyEqual(result.x1, 0.5) && approximatelyEqual(result.x2, 2.0));
    assert(ok);

    std::cout << "OK\n";
}

// -----------------------------------------------
// Главная функция тестов
// -----------------------------------------------
int main() {
    std::cout << "\n========== ЗАПУСК ВСЕХ ТЕСТОВ ==========\n\n";

    // Тесты BigFloat
    std::cout << "--- Арифметика (BigFloat) ---\n";
    testBigFloatAddition();
    testBigFloatSubtraction();
    testBigFloatMultiplication();
    testBigFloatDivision();
    testBigFloatSqrt();

    // Тесты Parser
    std::cout << "\n--- Валидация входных данных (Parser) ---\n";
    testParserValidInputs();
    testParserInvalidInputs();

    // Тесты Solver
    std::cout << "\n--- Решение уравнений (Solver) ---\n";
    testSolverTwoRoots();
    testSolverOneRoot();
    testSolverNoRoots();
    testSolverLinear();
    testSolverDegenerate();
    testSolverWithDecimals();

    std::cout << "\n========== ВСЕ ТЕСТЫ ПРОЙДЕНЫ  ==========\n\n";
    return 0;
}
