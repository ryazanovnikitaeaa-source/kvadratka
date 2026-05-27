#pragma once
// Parser.hpp — разбор и проверка входных коэффициентов
// Реализуем простую систему валидации на основе паттерна "Интерпретатор":
// каждое правило — это отдельная функция-проверка, которая интерпретирует
// строку и возвращает true/false + сообщение об ошибке.

#include <string>
#include <vector>
#include "BigFloat.hpp"

// -----------------------------------------------
// Структура ParseResult — результат разбора одного коэффициента
// -----------------------------------------------
struct ParseResult {
    bool isValid;        // true если строка корректна
    std::string errorMessage; // текст ошибки если isValid == false
    BigFloat value;      // разобранное значение (если isValid == true)

    // Конструктор успешного результата
    ParseResult(BigFloat val) : isValid(true), errorMessage(""), value(val) {}

    // Конструктор ошибки
    ParseResult(const std::string& error) : isValid(false), errorMessage(error), value(BigFloat(0)) {}
};

// -----------------------------------------------
// Класс Parser — отвечает за проверку и разбор строки
// Паттерн "Интерпретатор": каждый метод — одно правило грамматики
// -----------------------------------------------
class Parser {
public:

    // Главная функция: разбираем строку и возвращаем результат
    ParseResult parse(const std::string& input) {
        // Шаг 1: проверяем, что строка не пустая
        ParseResult emptyCheck = checkNotEmpty(input);
        if (!emptyCheck.isValid) return emptyCheck;

        // Шаг 2: убираем пробелы по краям (trim)
        std::string trimmed = trim(input);

        // Шаг 3: ещё раз проверяем на пустоту после trim
        if (trimmed.empty()) {
            return ParseResult("Ошибка: строка содержит только пробелы");
        }

        // Шаг 4: проверяем допустимые символы
        ParseResult charsCheck = checkAllowedChars(trimmed);
        if (!charsCheck.isValid) return charsCheck;

        // Шаг 5: проверяем знак числа (не более одного в начале)
        ParseResult signCheck = checkSign(trimmed);
        if (!signCheck.isValid) return signCheck;

        // Шаг 6: проверяем точку (не более одной)
        ParseResult dotCheck = checkDot(trimmed);
        if (!dotCheck.isValid) return dotCheck;

        // Шаг 7: проверяем, что есть хотя бы одна цифра
        ParseResult digitCheck = checkHasDigits(trimmed);
        if (!digitCheck.isValid) return digitCheck;

        // Шаг 8: проверяем, что цифры есть до и после точки (если точка есть)
        ParseResult dotSidesCheck = checkDigitsAroundDot(trimmed);
        if (!dotSidesCheck.isValid) return dotSidesCheck;

        // Все проверки пройдены — разбираем число
        BigFloat value(trimmed);
        return ParseResult(value);
    }

private:

    // -----------------------------------------------
    // Правило 1: строка не должна быть пустой
    // -----------------------------------------------
    ParseResult checkNotEmpty(const std::string& str) {
        if (str.empty()) {
            return ParseResult("Ошибка: пустая строка — введите число");
        }
        return ParseResult(BigFloat(0)); // заглушка, isValid = true
    }

    // -----------------------------------------------
    // Правило 2: допустимы только цифры, точка и знаки +/-
    // -----------------------------------------------
    ParseResult checkAllowedChars(const std::string& str) {
        for (int i = 0; i < (int)str.size(); i++) {
            char ch = str[i];
            // Проверяем каждый символ: допустимы цифры 0-9, точка, плюс и минус
            bool isDigit = (ch >= '0' && ch <= '9');
            bool isDot = (ch == '.');
            bool isSign = (ch == '+' || ch == '-');

            if (!isDigit && !isDot && !isSign) {
                std::string msg = "Ошибка: недопустимый символ '";
                msg += ch;
                msg += "' на позиции " + std::to_string(i + 1);
                return ParseResult(msg);
            }

            // Знак +/- допустим только на первой позиции
            if (isSign && i != 0) {
                std::string msg = "Ошибка: знак '";
                msg += ch;
                msg += "' может быть только в начале числа, но найден на позиции " + std::to_string(i + 1);
                return ParseResult(msg);
            }
        }
        return ParseResult(BigFloat(0)); // всё хорошо
    }

    // -----------------------------------------------
    // Правило 3: знак числа должен быть не более одного и только в начале
    // -----------------------------------------------
    ParseResult checkSign(const std::string& str) {
        int signCount = 0;
        for (char ch : str) {
            if (ch == '+' || ch == '-') signCount++;
        }
        // Знак может быть максимум один (и только в начале — это проверено выше)
        if (signCount > 1) {
            return ParseResult("Ошибка: число содержит более одного знака +/-");
        }
        return ParseResult(BigFloat(0));
    }

    // -----------------------------------------------
    // Правило 4: в числе не должно быть более одной точки
    // -----------------------------------------------
    ParseResult checkDot(const std::string& str) {
        int dotCount = 0;
        // Здесь проверяем, есть ли точка в строке, и если есть — одна ли она
        for (char ch : str) {
            if (ch == '.') dotCount++;
        }
        if (dotCount > 1) {
            return ParseResult("Ошибка: в числе не может быть более одной десятичной точки");
        }
        return ParseResult(BigFloat(0));
    }

    // -----------------------------------------------
    // Правило 5: в строке должна быть хотя бы одна цифра
    // -----------------------------------------------
    ParseResult checkHasDigits(const std::string& str) {
        bool hasDigit = false;
        for (char ch : str) {
            if (ch >= '0' && ch <= '9') {
                hasDigit = true;
                break;
            }
        }
        if (!hasDigit) {
            return ParseResult("Ошибка: строка не содержит ни одной цифры");
        }
        return ParseResult(BigFloat(0));
    }

    // -----------------------------------------------
    // Правило 6: если точка есть, то до неё и после неё должны быть цифры
    // Например, ".5" или "5." — некорректны (нет цифр с одной стороны)
    // -----------------------------------------------
    ParseResult checkDigitsAroundDot(const std::string& str) {
        // Ищем позицию точки
        int dotPos = -1;
        for (int i = 0; i < (int)str.size(); i++) {
            if (str[i] == '.') {
                dotPos = i;
                break;
            }
        }

        if (dotPos == -1) {
            return ParseResult(BigFloat(0)); // точки нет — проверка не нужна
        }

        // Проверяем, есть ли хотя бы одна цифра до точки (не считая знак)
        bool hasDigitBefore = false;
        int startPos = (str[0] == '+' || str[0] == '-') ? 1 : 0;
        for (int i = startPos; i < dotPos; i++) {
            if (str[i] >= '0' && str[i] <= '9') {
                hasDigitBefore = true;
                break;
            }
        }

        // Проверяем, есть ли хотя бы одна цифра после точки
        bool hasDigitAfter = false;
        for (int i = dotPos + 1; i < (int)str.size(); i++) {
            if (str[i] >= '0' && str[i] <= '9') {
                hasDigitAfter = true;
                break;
            }
        }

        if (!hasDigitBefore) {
            return ParseResult("Ошибка: перед десятичной точкой нет цифры (например, '.5' — некорректно, надо '0.5')");
        }
        if (!hasDigitAfter) {
            return ParseResult("Ошибка: после десятичной точки нет цифры (например, '5.' — некорректно, надо '5.0')");
        }

        return ParseResult(BigFloat(0));
    }

    // -----------------------------------------------
    // Вспомогательная функция: убираем пробелы в начале и конце строки
    // -----------------------------------------------
    std::string trim(const std::string& str) {
        int start = 0;
        int end = (int)str.size() - 1;

        // Двигаемся с начала пока есть пробелы
        while (start <= end && str[start] == ' ') {
            start++;
        }
        // Двигаемся с конца пока есть пробелы
        while (end >= start && str[end] == ' ') {
            end--;
        }

        if (start > end) return "";
        return str.substr(start, end - start + 1);
    }
};
