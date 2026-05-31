#pragma once
// Solver.hpp — решение квадратного уравнения ax^2 + bx + c = 0
// D = b*b - 4*a*c
// D > 0: два вещественных корня
// D = 0: один корень
// D < 0: два комплексных корня: x = (-b ± i*sqrt(|D|)) / (2a)
// a = 0: линейное или вырожденное

#include <string>
#include <vector>
#include "BigFloat.hpp"

// -----------------------------------------------
// Структура SolverResult — результат решения уравнения
// -----------------------------------------------
struct SolverResult {
    enum Type {
        TWO_ROOTS,        // два вещественных корня
        ONE_ROOT,         // один корень (D = 0)
        COMPLEX_ROOTS,    // два комплексных корня (D < 0)
        LINEAR,           // линейное уравнение (a = 0)
        DEGENERATE        // вырожденное (a = 0, b = 0)
    };

    Type type;
    BigFloat x1;            // первый вещественный корень (или вещественная часть)
    BigFloat x2;            // второй вещественный корень (или вещественная часть, равна x1)
    BigFloat imaginaryPart; // мнимая часть (для комплексных корней: ±imaginaryPart*i)
    BigFloat discriminant;

    SolverResult() : type(DEGENERATE), x1(0), x2(0), imaginaryPart(0), discriminant(0) {}
};

// -----------------------------------------------
// Класс Solver — решает квадратное уравнение
// -----------------------------------------------
class Solver {
public:

    SolverResult solve(const BigFloat& a, const BigFloat& b, const BigFloat& c) {
        SolverResult result;

        // ---- Случай 1: a = 0 ----
        if (a.isZero()) {
            if (b.isZero()) {
                result.type = SolverResult::DEGENERATE;
                return result;
            }
            // Линейное: bx + c = 0 → x = -c / b
            result.type = SolverResult::LINEAR;
            BigFloat negC = -c;
            result.x1 = BigFloat::divide(negC, b, BigFloat::SQRT_PRECISION);
            return result;
        }

        // ---- Случай 2: квадратное уравнение ----
        BigFloat bSquared = b * b;
        BigFloat four(4);
        BigFloat fourAC  = four * a * c;
        BigFloat discriminant = bSquared - fourAC;

        result.discriminant = discriminant;

        BigFloat two(2);
        BigFloat twoA = two * a;

        if (discriminant.negative && !discriminant.isZero()) {
            // D < 0 — комплексные корни:
            // Вещественная часть: -b / (2a)
            // Мнимая часть:       sqrt(|D|) / (2a)
            result.type = SolverResult::COMPLEX_ROOTS;

            BigFloat negB = -b;
            result.x1 = BigFloat::divide(negB, twoA, BigFloat::SQRT_PRECISION);
            result.x2 = result.x1; // одинаковая вещественная часть

            BigFloat absD = discriminant;
            absD.negative = false;
            BigFloat sqrtAbsD = BigFloat::sqrt(absD);
            result.imaginaryPart = BigFloat::divide(sqrtAbsD, twoA, BigFloat::SQRT_PRECISION);
            // Мнимая часть всегда положительная (знак ± указывается при выводе)
            if (result.imaginaryPart.negative) result.imaginaryPart.negative = false;

            return result;
        }

        if (discriminant.isZero()) {
            // D = 0 — один корень
            result.type = SolverResult::ONE_ROOT;
            BigFloat negB = -b;
            result.x1 = BigFloat::divide(negB, twoA, BigFloat::SQRT_PRECISION);
            return result;
        }

        // D > 0 — два вещественных корня
        result.type = SolverResult::TWO_ROOTS;
        BigFloat sqrtD = BigFloat::sqrt(discriminant);
        BigFloat negB  = -b;

        BigFloat numerator1 = negB + sqrtD;
        result.x1 = BigFloat::divide(numerator1, twoA, BigFloat::SQRT_PRECISION);

        BigFloat numerator2 = negB - sqrtD;
        result.x2 = BigFloat::divide(numerator2, twoA, BigFloat::SQRT_PRECISION);

        return result;
    }

    // Вывод результата
    void printResult(const BigFloat& a, const BigFloat& b, const BigFloat& c,
                     const SolverResult& result) {
        std::cout << "\n========================================\n";
        std::cout << "Уравнение: (" << a << ")x^2 + (" << b << ")x + (" << c << ") = 0\n";
        std::cout << "========================================\n";

        if (result.type == SolverResult::DEGENERATE) {
            if (a.isZero() && b.isZero() && c.isZero()) {
                std::cout << "Вырожденное уравнение: 0 = 0\n";
                std::cout << "Решение: любое число x является решением\n";
            } else {
                std::cout << "Вырожденное уравнение: нет решений\n";
            }
        } else if (result.type == SolverResult::LINEAR) {
            std::cout << "Линейное уравнение (a = 0): " << b << " * x + " << c << " = 0\n";
            std::cout << "x = " << result.x1 << "\n";
        } else if (result.type == SolverResult::COMPLEX_ROOTS) {
            std::cout << "Дискриминант D = " << result.discriminant << " < 0\n";
            std::cout << "Два комплексных корня:\n";
            // x1 = re + im*i,  x2 = re - im*i
            std::cout << "  x1 = " << result.x1 << " + " << result.imaginaryPart << "i\n";
            std::cout << "  x2 = " << result.x2 << " - " << result.imaginaryPart << "i\n";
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
