#pragma once
// Parser.hpp — разбор и проверка входных коэффициентов
// Паттерн "Интерпретатор": каждое правило — отдельная функция-проверка.

#include <string>
#include <vector>
#include "BigFloat.hpp"

// -----------------------------------------------
// Структура ParseResult — результат разбора одного коэффициента
// -----------------------------------------------
struct ParseResult {
    bool isValid;
    std::string errorMessage;
    BigFloat value;

    ParseResult(BigFloat val) : isValid(true), errorMessage(""), value(val) {}
    ParseResult(const std::string& error) : isValid(false), errorMessage(error), value(BigFloat(0)) {}
};

// -----------------------------------------------
// Класс Parser — отвечает за проверку и разбор строки
// Паттерн "Интерпретатор": каждый метод — одно правило грамматики
// -----------------------------------------------
class Parser {
public:

    // Разбор одного коэффициента из строки
    ParseResult parse(const std::string& input) {
        ParseResult emptyCheck = checkNotEmpty(input);
        if (!emptyCheck.isValid) return emptyCheck;

        std::string trimmed = trim(input);

        if (trimmed.empty()) {
            return ParseResult("Ошибка: строка содержит только пробелы");
        }

        ParseResult charsCheck = checkAllowedChars(trimmed);
        if (!charsCheck.isValid) return charsCheck;

        ParseResult signCheck = checkSign(trimmed);
        if (!signCheck.isValid) return signCheck;

        ParseResult dotCheck = checkDot(trimmed);
        if (!dotCheck.isValid) return dotCheck;

        ParseResult digitCheck = checkHasDigits(trimmed);
        if (!digitCheck.isValid) return digitCheck;

        ParseResult dotSidesCheck = checkDigitsAroundDot(trimmed);
        if (!dotSidesCheck.isValid) return dotSidesCheck;

        BigFloat value(trimmed);
        return ParseResult(value);
    }

    // Разбор строки вида "a b c" — три коэффициента через пробел.
    // Возвращает три ParseResult. Если токенов не три — возвращает ошибку в первом элементе.
    std::vector<ParseResult> parseThree(const std::string& input) {
        std::vector<std::string> tokens = splitBySpaces(input);

        if (tokens.size() != 3) {
            std::string msg = "Ошибка: нужно ввести ровно три числа через пробел, а получено " +
                              std::to_string(tokens.size());
            return { ParseResult(msg), ParseResult(BigFloat(0)), ParseResult(BigFloat(0)) };
        }

        return { parse(tokens[0]), parse(tokens[1]), parse(tokens[2]) };
    }

private:

    // Разбивает строку по пробелам, игнорируя повторные пробелы
    std::vector<std::string> splitBySpaces(const std::string& str) {
        std::vector<std::string> tokens;
        std::string current;
        for (char ch : str) {
            if (ch == ' ' || ch == '\t') {
                if (!current.empty()) {
                    tokens.push_back(current);
                    current.clear();
                }
            } else {
                current += ch;
            }
        }
        if (!current.empty()) tokens.push_back(current);
        return tokens;
    }

    // -----------------------------------------------
    // Правило 1: строка не должна быть пустой
    // -----------------------------------------------
    ParseResult checkNotEmpty(const std::string& str) {
        if (str.empty()) {
            return ParseResult("Ошибка: пустая строка — введите число");
        }
        return ParseResult(BigFloat(0));
    }

    // -----------------------------------------------
    // Правило 2: допустимы только цифры, точка и знаки +/-
    // -----------------------------------------------
    ParseResult checkAllowedChars(const std::string& str) {
        for (int i = 0; i < (int)str.size(); i++) {
            char ch = str[i];
            bool isDigit = (ch >= '0' && ch <= '9');
            bool isDot   = (ch == '.');
            bool isSign  = (ch == '+' || ch == '-');

            if (!isDigit && !isDot && !isSign) {
                std::string msg = "Ошибка: недопустимый символ '";
                msg += ch;
                msg += "' на позиции " + std::to_string(i + 1);
                return ParseResult(msg);
            }

            if (isSign && i != 0) {
                std::string msg = "Ошибка: знак '";
                msg += ch;
                msg += "' может быть только в начале числа, но найден на позиции " + std::to_string(i + 1);
                return ParseResult(msg);
            }
        }
        return ParseResult(BigFloat(0));
    }

    // -----------------------------------------------
    // Правило 3: не более одного знака и только в начале
    // -----------------------------------------------
    ParseResult checkSign(const std::string& str) {
        int signCount = 0;
        for (char ch : str) {
            if (ch == '+' || ch == '-') signCount++;
        }
        if (signCount > 1) {
            return ParseResult("Ошибка: число содержит более одного знака +/-");
        }
        return ParseResult(BigFloat(0));
    }

    // -----------------------------------------------
    // Правило 4: не более одной точки
    // -----------------------------------------------
    ParseResult checkDot(const std::string& str) {
        int dotCount = 0;
        for (char ch : str) {
            if (ch == '.') dotCount++;
        }
        if (dotCount > 1) {
            return ParseResult("Ошибка: в числе не может быть более одной десятичной точки");
        }
        return ParseResult(BigFloat(0));
    }

    // -----------------------------------------------
    // Правило 5: хотя бы одна цифра
    // -----------------------------------------------
    ParseResult checkHasDigits(const std::string& str) {
        bool hasDigit = false;
        for (char ch : str) {
            if (ch >= '0' && ch <= '9') { hasDigit = true; break; }
        }
        if (!hasDigit) {
            return ParseResult("Ошибка: строка не содержит ни одной цифры");
        }
        return ParseResult(BigFloat(0));
    }

    // -----------------------------------------------
    // Правило 6: цифры с обеих сторон от точки
    // -----------------------------------------------
    ParseResult checkDigitsAroundDot(const std::string& str) {
        int dotPos = -1;
        for (int i = 0; i < (int)str.size(); i++) {
            if (str[i] == '.') { dotPos = i; break; }
        }
        if (dotPos == -1) return ParseResult(BigFloat(0));

        bool hasDigitBefore = false;
        int startPos = (str[0] == '+' || str[0] == '-') ? 1 : 0;
        for (int i = startPos; i < dotPos; i++) {
            if (str[i] >= '0' && str[i] <= '9') { hasDigitBefore = true; break; }
        }

        bool hasDigitAfter = false;
        for (int i = dotPos + 1; i < (int)str.size(); i++) {
            if (str[i] >= '0' && str[i] <= '9') { hasDigitAfter = true; break; }
        }

        if (!hasDigitBefore)
            return ParseResult("Ошибка: перед десятичной точкой нет цифры (например, '.5' — некорректно, надо '0.5')");
        if (!hasDigitAfter)
            return ParseResult("Ошибка: после десятичной точки нет цифры (например, '5.' — некорректно, надо '5.0')");

        return ParseResult(BigFloat(0));
    }

    // -----------------------------------------------
    // Убираем пробелы в начале и конце строки
    // -----------------------------------------------
    std::string trim(const std::string& str) {
        int start = 0;
        int end = (int)str.size() - 1;
        while (start <= end && str[start] == ' ') start++;
        while (end >= start && str[end] == ' ')   end--;
        if (start > end) return "";
        return str.substr(start, end - start + 1);
    }
};
