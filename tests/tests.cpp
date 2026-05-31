// tests.cpp — набор тестов для проверки работы программы
// Проверяем: BigFloat-арифметику, Parser и Solver (включая комплексные корни).

#include <iostream>
#include <cassert>
#include <string>
#include <cmath>
#include "BigFloat.hpp"
#include "Parser.hpp"
#include "Solver.hpp"

bool approximatelyEqual(const BigFloat& bigVal, double expected, double epsilon = 1e-6) {
    std::string str = bigVal.toString();
    double actual = std::stod(str);
    return std::abs(actual - expected) < epsilon;
}

// -----------------------------------------------
// ТЕСТЫ ДЛЯ BigFloat
// -----------------------------------------------

void testBigFloatAddition() {
    std::cout << "[Тест] BigFloat: сложение... ";
    BigFloat a("1"), b("2");
    assert((a + b).toString() == "3");
    assert((BigFloat("-5") + BigFloat("3")).toString() == "-2");
    assert((BigFloat("1.5") + BigFloat("2.5")).toString() == "4");
    assert((BigFloat("0") + BigFloat("0")).toString() == "0");
    std::cout << "OK\n";
}

void testBigFloatSubtraction() {
    std::cout << "[Тест] BigFloat: вычитание... ";
    assert((BigFloat("5") - BigFloat("3")).toString() == "2");
    assert((BigFloat("3") - BigFloat("5")).toString() == "-2");
    assert((BigFloat("1.5") - BigFloat("0.5")).toString() == "1");
    assert((BigFloat("0") - BigFloat("0")).toString() == "0");
    std::cout << "OK\n";
}

void testBigFloatMultiplication() {
    std::cout << "[Тест] BigFloat: умножение... ";
    assert((BigFloat("3") * BigFloat("4")).toString() == "12");
    assert((BigFloat("-3") * BigFloat("4")).toString() == "-12");
    assert((BigFloat("-3") * BigFloat("-4")).toString() == "12");
    assert((BigFloat("1.5") * BigFloat("2")).toString() == "3");
    assert((BigFloat("0") * BigFloat("12345")).toString() == "0");
    std::cout << "OK\n";
}

void testBigFloatDivision() {
    std::cout << "[Тест] BigFloat: деление... ";
    assert(BigFloat::divide(BigFloat("10"), BigFloat("2"), 10).toString() == "5");
    assert(BigFloat::divide(BigFloat("1"), BigFloat("4"), 10).toString() == "0.25");
    std::string s = BigFloat::divide(BigFloat("10"), BigFloat("3"), 5).toString();
    assert(s.find("3.33333") != std::string::npos || s.substr(0, 7) == "3.33333");
    std::cout << "OK\n";
}

void testBigFloatSqrt() {
    std::cout << "[Тест] BigFloat: квадратный корень... ";
    assert(approximatelyEqual(BigFloat::sqrt(BigFloat("4")), 2.0));
    assert(approximatelyEqual(BigFloat::sqrt(BigFloat("9")), 3.0));
    assert(approximatelyEqual(BigFloat::sqrt(BigFloat("2")), 1.41421356237, 1e-5));
    assert(BigFloat::sqrt(BigFloat("0")).toString() == "0");
    std::cout << "OK\n";
}

// -----------------------------------------------
// ТЕСТЫ ДЛЯ Parser
// -----------------------------------------------

void testParserValidInputs() {
    std::cout << "[Тест] Parser: корректные одиночные строки... ";
    Parser parser;
    assert(parser.parse("42").isValid);
    assert(parser.parse("3.14").isValid);
    assert(parser.parse("-2.5").isValid);
    assert(parser.parse("0").isValid);
    assert(parser.parse("+5").isValid);
    assert(parser.parse("  3.14  ").isValid);
    std::cout << "OK\n";
}

void testParserInvalidInputs() {
    std::cout << "[Тест] Parser: некорректные одиночные строки... ";
    Parser parser;
    assert(!parser.parse("").isValid);
    assert(!parser.parse("3.1a4").isValid);
    assert(!parser.parse("3.1.4").isValid);
    assert(!parser.parse("-").isValid);
    assert(!parser.parse("3-5").isValid);
    assert(!parser.parse("3.").isValid);
    assert(!parser.parse(".5").isValid);
    std::cout << "OK\n";
}

void testParserThreeValid() {
    std::cout << "[Тест] Parser: корректный ввод трёх коэффициентов... ";
    Parser parser;
    auto r = parser.parseThree("1 -5 6");
    assert(r[0].isValid && r[1].isValid && r[2].isValid);
    assert(r[0].value.toString() == "1");
    assert(r[1].value.toString() == "-5");
    assert(r[2].value.toString() == "6");

    auto r2 = parser.parseThree("  1.5   -2.5   1.0  ");
    assert(r2[0].isValid && r2[1].isValid && r2[2].isValid);
    std::cout << "OK\n";
}

void testParserThreeInvalid() {
    std::cout << "[Тест] Parser: некорректный ввод трёх коэффициентов... ";
    Parser parser;
    // Неверное количество
    assert(!parser.parseThree("1 2").at(0).isValid);
    assert(!parser.parseThree("1 2 3 4").at(0).isValid);
    assert(!parser.parseThree("").at(0).isValid);
    // Ошибка в одном из коэффициентов
    auto r = parser.parseThree("1 abc 3");
    assert(!r[1].isValid);
    std::cout << "OK\n";
}

// -----------------------------------------------
// ТЕСТЫ ДЛЯ Solver
// -----------------------------------------------

void testSolverTwoRoots() {
    std::cout << "[Тест] Solver: два корня (x^2 - 5x + 6 = 0 → x=2, x=3)... ";
    Solver solver;
    SolverResult r = solver.solve(BigFloat("1"), BigFloat("-5"), BigFloat("6"));
    assert(r.type == SolverResult::TWO_ROOTS);
    bool ok = (approximatelyEqual(r.x1, 3.0) && approximatelyEqual(r.x2, 2.0)) ||
              (approximatelyEqual(r.x1, 2.0) && approximatelyEqual(r.x2, 3.0));
    assert(ok);
    std::cout << "OK\n";
}

void testSolverOneRoot() {
    std::cout << "[Тест] Solver: один корень (x^2 - 2x + 1 = 0 → x=1)... ";
    Solver solver;
    SolverResult r = solver.solve(BigFloat("1"), BigFloat("-2"), BigFloat("1"));
    assert(r.type == SolverResult::ONE_ROOT);
    assert(approximatelyEqual(r.x1, 1.0));
    std::cout << "OK\n";
}

void testSolverComplexRoots() {
    std::cout << "[Тест] Solver: комплексные корни (x^2 + 1 = 0 → x = ±i)... ";
    Solver solver;
    // x^2 + 0x + 1 = 0: D = -4, re = 0, im = 1
    SolverResult r = solver.solve(BigFloat("1"), BigFloat("0"), BigFloat("1"));
    assert(r.type == SolverResult::COMPLEX_ROOTS);
    assert(approximatelyEqual(r.x1, 0.0, 1e-5));          // вещественная часть = 0
    assert(approximatelyEqual(r.imaginaryPart, 1.0, 1e-5)); // мнимая часть = 1

    std::cout << "OK\n";
}

void testSolverComplexRoots2() {
    std::cout << "[Тест] Solver: комплексные корни (x^2 - 2x + 5 = 0 → x = 1 ± 2i)... ";
    Solver solver;
    // D = 4 - 20 = -16, re = 1, im = 2
    SolverResult r = solver.solve(BigFloat("1"), BigFloat("-2"), BigFloat("5"));
    assert(r.type == SolverResult::COMPLEX_ROOTS);
    assert(approximatelyEqual(r.x1, 1.0, 1e-5));           // вещественная часть = 1
    assert(approximatelyEqual(r.imaginaryPart, 2.0, 1e-5)); // мнимая часть = 2
    std::cout << "OK\n";
}

void testSolverLinear() {
    std::cout << "[Тест] Solver: линейное уравнение (2x + 4 = 0 → x=-2)... ";
    Solver solver;
    SolverResult r = solver.solve(BigFloat("0"), BigFloat("2"), BigFloat("4"));
    assert(r.type == SolverResult::LINEAR);
    assert(approximatelyEqual(r.x1, -2.0));
    std::cout << "OK\n";
}

void testSolverDegenerate() {
    std::cout << "[Тест] Solver: вырожденное уравнение (0x^2 + 0x + 5 = 0)... ";
    Solver solver;
    SolverResult r = solver.solve(BigFloat("0"), BigFloat("0"), BigFloat("5"));
    assert(r.type == SolverResult::DEGENERATE);
    std::cout << "OK\n";
}

void testSolverWithDecimals() {
    std::cout << "[Тест] Solver: дробные коэффициенты (1.0x^2 - 2.5x + 1.0 = 0)... ";
    Solver solver;
    SolverResult r = solver.solve(BigFloat("1.0"), BigFloat("-2.5"), BigFloat("1.0"));
    assert(r.type == SolverResult::TWO_ROOTS);
    bool ok = (approximatelyEqual(r.x1, 2.0) && approximatelyEqual(r.x2, 0.5)) ||
              (approximatelyEqual(r.x1, 0.5) && approximatelyEqual(r.x2, 2.0));
    assert(ok);
    std::cout << "OK\n";
}

// -----------------------------------------------
// Главная функция тестов
// -----------------------------------------------
int main() {
    std::cout << "\n========== ЗАПУСК ВСЕХ ТЕСТОВ ==========\n\n";

    std::cout << "--- Арифметика (BigFloat) ---\n";
    testBigFloatAddition();
    testBigFloatSubtraction();
    testBigFloatMultiplication();
    testBigFloatDivision();
    testBigFloatSqrt();

    std::cout << "\n--- Валидация входных данных (Parser) ---\n";
    testParserValidInputs();
    testParserInvalidInputs();
    testParserThreeValid();
    testParserThreeInvalid();

    std::cout << "\n--- Решение уравнений (Solver) ---\n";
    testSolverTwoRoots();
    testSolverOneRoot();
    testSolverComplexRoots();
    testSolverComplexRoots2();
    testSolverLinear();
    testSolverDegenerate();
    testSolverWithDecimals();

    std::cout << "\n========== ВСЕ ТЕСТЫ ПРОЙДЕНЫ  ==========\n\n";
    return 0;
}
