// main.cpp — точка входа в программу
// Читаем коэффициенты a, b, c в одну строку через пробел,
// проверяем через Parser, решаем через Solver.

#include <iostream>
#include <string>
#include "BigFloat.hpp"
#include "Parser.hpp"
#include "Solver.hpp"
#ifdef _WIN32
#include <windows.h>
#endif

int main() {
    #ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
    #endif

    std::cout << "==============================================\n";
    std::cout << "  Решение квадратного уравнения ax^2+bx+c=0  \n";
    std::cout << "  (длинная арифметика, до 10^5 знаков)       \n";
    std::cout << "==============================================\n\n";
    std::cout << "Введите коэффициенты a, b, c через пробел\n";
    std::cout << "(можно дробные: например, 1 -5 6  или  1.5 -2.5 1.0)\n\n";

    Parser parser;
    BigFloat a, b, c;

    while (true) {
        std::cout << "Введите a b c: ";
        std::string line;
        std::getline(std::cin, line);

        std::vector<ParseResult> results = parser.parseThree(line);

        // Если первый результат — ошибка количества токенов, выводим её
        if (!results[0].isValid && results.size() == 3 &&
            !results[1].isValid && !results[2].isValid &&
            results[1].value.toString() == "0" && results[2].value.toString() == "0") {
            // Это ошибка parseThree (неверное кол-во токенов)
            std::cout << results[0].errorMessage << "\n";
            std::cout << "Попробуйте ещё раз.\n\n";
            continue;
        }

        // Более надёжная проверка: если токенов не три — первый невалиден, остальные — заглушки
        bool tokenCountError = (!results[0].isValid);
        // Проверяем каждый из трёх
        bool hasError = false;
        for (int i = 0; i < 3; i++) {
            if (!results[i].isValid) {
                std::string names[] = {"a", "b", "c"};
                if (i == 0 && tokenCountError) {
                    std::cout << results[0].errorMessage << "\n";
                    hasError = true;
                    break;
                }
                std::cout << "Ошибка в коэффициенте " << names[i] << ": "
                          << results[i].errorMessage << "\n";
                hasError = true;
                break;
            }
        }

        if (hasError) {
            std::cout << "Попробуйте ещё раз.\n\n";
            continue;
        }

        a = results[0].value;
        b = results[1].value;
        c = results[2].value;
        break;
    }

    Solver solver;
    SolverResult result = solver.solve(a, b, c);
    solver.printResult(a, b, c, result);

    std::cout << "\nНажмите Enter, чтобы выйти...";
    std::cin.ignore();
    std::cin.get();

    return 0;
}
