#pragma once
// Solver.hpp — решение квадратного уравнения ax^2 + bx + c = 0
// Формула дискриминанта: D = b*b - 4*a*c
// Если D > 0: два вещественных корня: x1 = (-b + sqrt(D)) / (2a), x2 = (-b - sqrt(D)) / (2a)
// Если D = 0: один корень: x = -b / (2a)
// Если D < 0: вещественных корней нет (комплексные — не реализуем)
// Если a = 0: уравнение линейное: bx + c = 0, x = -c / b (или вырожденное)

#include <string>
#include <vector>
#include "BigFloat.hpp"

// -----------------------------------------------
// Структура SolverResult — результат решения уравнения
// -----------------------------------------------
struct SolverResult {
    // Тип результата — одно из четырёх состояний
    enum Type {
        TWO_ROOTS,       // два вещественных корня
        ONE_ROOT,        // один корень (дискриминант = 0)
        NO_REAL_ROOTS,   // нет вещественных корней (D < 0)
        LINEAR,          // уравнение линейное (a = 0)
        DEGENERATE       // вырожденное (a = 0, b = 0)
    };

    Type type;
    BigFloat x1;   // первый корень (или единственный)
    BigFloat x2;   // второй корень
    BigFloat discriminant; // значение дискриминанта

    // Конструктор по умолчанию
    SolverResult() : type(DEGENERATE), x1(0), x2(0), discriminant(0) {}
};

// -----------------------------------------------
// Класс Solver — решает квадратное уравнение
// -----------------------------------------------
class Solver {
public:

    // Главная функция: принимает коэффициенты, возвращает результат
    SolverResult solve(const BigFloat& a, const BigFloat& b, const BigFloat& c) {
        SolverResult result;

        // ---- Случай 1: a = 0 — уравнение линейное или вырожденное ----
        if (a.isZero()) {
            if (b.isZero()) {
                // Если a = 0 и b = 0: уравнение вырождается в 0*x + c = 0
                // Это либо 0 = 0 (бесконечно много решений, если c = 0)
                // либо c = 0 (нет решений)
                result.type = SolverResult::DEGENERATE;
                return result;
            }

            // a = 0, b != 0: линейное уравнение bx + c = 0 → x = -c / b
            result.type = SolverResult::LINEAR;
            BigFloat negC = -c; // минус c
            result.x1 = BigFloat::divide(negC, b, BigFloat::SQRT_PRECISION);
            return result;
        }

        // ---- Случай 2: a != 0 — квадратное уравнение ----
        // Вычисляем дискриминант: D = b*b - 4*a*c
        BigFloat bSquared = b * b;            // b^2
        BigFloat four(4);
        BigFloat fourAC = four * a * c;       // 4*a*c
        BigFloat discriminant = bSquared - fourAC; // D = b^2 - 4ac

        result.discriminant = discriminant;

        // Вычисляем 2*a (нужно для знаменателя формулы)
        BigFloat two(2);
        BigFloat twoA = two * a;

        if (discriminant.negative && !discriminant.isZero()) {
            // D < 0 — вещественных корней нет
            result.type = SolverResult::NO_REAL_ROOTS;
            return result;
        }

        if (discriminant.isZero()) {
            // D = 0 — один корень: x = -b / (2a)
            result.type = SolverResult::ONE_ROOT;
            BigFloat negB = -b;
            result.x1 = BigFloat::divide(negB, twoA, BigFloat::SQRT_PRECISION);
            return result;
        }

        // D > 0 — два вещественных корня
        result.type = SolverResult::TWO_ROOTS;

        // Вычисляем sqrt(D)
        BigFloat sqrtD = BigFloat::sqrt(discriminant);

        // x1 = (-b + sqrt(D)) / (2a)
        BigFloat negB = -b;
        BigFloat numerator1 = negB + sqrtD;
        result.x1 = BigFloat::divide(numerator1, twoA, BigFloat::SQRT_PRECISION);

        // x2 = (-b - sqrt(D)) / (2a)
        BigFloat numerator2 = negB - sqrtD;
        result.x2 = BigFloat::divide(numerator2, twoA, BigFloat::SQRT_PRECISION);

        return result;
    }

    // Функция для красивого вывода результата
    void printResult(const BigFloat& a, const BigFloat& b, const BigFloat& c, const SolverResult& result) {
        std::cout << "\n========================================\n";
        std::cout << "Уравнение: (" << a << ")x^2 + (" << b << ")x + (" << c << ") = 0\n";
        std::cout << "========================================\n";

        if (result.type == SolverResult::DEGENERATE) {
            // Вырожденный случай
            if (a.isZero() && b.isZero() && c.isZero()) {
                std::cout << "Вырожденное уравнение: 0 = 0\n";
                std::cout << "Решение: любое число x является решением\n";
            } else {
                std::cout << "Вырожденное уравнение: нет решений\n";
            }
        } else if (result.type == SolverResult::LINEAR) {
            std::cout << "Линейное уравнение (a = 0): " << b << " * x + " << c << " = 0\n";
            std::cout << "x = " << result.x1 << "\n";
        } else if (result.type == SolverResult::NO_REAL_ROOTS) {
            std::cout << "Дискриминант D = " << result.discriminant << " < 0\n";
            std::cout << "Вещественных корней нет\n";
        } else if (result.type == SolverResult::ONE_ROOT) {
            std::cout << "Дискриминант D = " << result.discriminant << " = 0\n";
            std::cout << "Один корень: x = " << result.x1 << "\n";
        } else if (result.type == SolverResult::TWO_ROOTS) {
            std::cout << "Дискриминант D = " << result.discriminant << "\n";
            std::cout << "Два вещественных корня:\n";
            std::cout << "  x1 = " << result.x1 << "\n";
            std::cout << "  x2 = " << result.x2 << "\n";
        }

        std::cout << "========================================\n\n";
    }
};
