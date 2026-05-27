// main.cpp — точка входа в программу
// Здесь мы читаем коэффициенты a, b, c с клавиатуры,
// проверяем их через Parser, а потом решаем уравнение через Solver.

#include <iostream>
#include <string>
#include "BigFloat.hpp"
#include "Parser.hpp"
#include "Solver.hpp"
//для отображения русских букв
#ifdef _WIN32
#include <windows.h>
#endif

// Вспомогательная функция: читаем коэффициент с повторным запросом при ошибке
// name — это имя коэффициента для вывода
BigFloat readCoefficient(const std::string& name) {
    Parser parser;

    while (true) {
        std::cout << "Введите коэффициент " << name << ": ";
        std::string input;
        std::getline(std::cin, input); // читаем всю строку (чтобы пробелы не мешали)

        // Передаём строку в парсер — он проверит все правила
        ParseResult result = parser.parse(input);

        if (result.isValid) {
            // Строка корректная — возвращаем разобранное число
            return result.value;
        } else {
            // Строка некорректная — выводим ошибку и просим ввести снова
            std::cout << result.errorMessage << "\n";
            std::cout << "Попробуйте ещё раз.\n\n";
        }
    }
}

int main() {
    //для отображения русских букв в консоли
    #ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
    #endif
    // Приветствие
    std::cout << "==============================================\n";
    std::cout << "  Решение квадратного уравнения ax^2+bx+c=0  \n";
    std::cout << "  (длинная арифметика, до 10^5 знаков)       \n";
    std::cout << "==============================================\n\n";
    std::cout << "Введите коэффициенты (можно дробные, например: 3.14 или -2.5)\n\n";

    // Читаем три коэффициента
    BigFloat a = readCoefficient("a");
    BigFloat b = readCoefficient("b");
    BigFloat c = readCoefficient("c");

    // Создаём объект решателя и запускаем решение
    Solver solver;
    SolverResult result = solver.solve(a, b, c);

    // Выводим результат на экран
    solver.printResult(a, b, c, result);

    std::cout << "\nНажмите Enter, чтобы выйти...";
    std::cin.ignore(); 
    std::cin.get();

    return 0;
}
