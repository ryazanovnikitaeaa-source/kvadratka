#pragma once

#include <vector>
#include <string>
#include <iostream>
#include <algorithm>
#include <stdexcept>

class BigFloat {
public:

    // Флаг знака (true, если число отрицательное)
    bool negative;

    // Вектор цифр целой части (от старшего разряда к младшему)
    std::vector<int> integerPart;

    // Вектор цифр дробной части
    std::vector<int> fractionalPart;

    // Точность вычислений после запятой
    static const int SQRT_PRECISION = 20;

    // Инициализация нулём
    BigFloat() : negative(false) {
        integerPart.push_back(0);
    }

    // Инициализация из строки
    BigFloat(const std::string& str) {
        fromString(str);
    }

    // Инициализация из целого числа
    BigFloat(int value) {
        negative = (value < 0);
        if (value < 0) value = -value;
        
        if (value == 0) {
            integerPart.push_back(0);
        } else {
            std::vector<int> reversed;
            while (value > 0) {
                reversed.push_back(value % 10);
                value /= 10;
            }
            for (int i = (int)reversed.size() - 1; i >= 0; i--) {
                integerPart.push_back(reversed[i]);
            }
        }
    }

    // Парсинг строкового представления числа
    void fromString(const std::string& str) {
        negative = false;
        integerPart.clear();
        fractionalPart.clear();

        int startIndex = 0;

        // Обработка знака
        if (str[0] == '-') {
            negative = true;
            startIndex = 1;
        } else if (str[0] == '+') {
            startIndex = 1;
        }

        // Поиск разделителя
        int dotPosition = -1;
        for (int i = startIndex; i < (int)str.size(); i++) {
            if (str[i] == '.') {
                dotPosition = i;
                break;
            }
        }

        // Разделение на целую и дробную части
        if (dotPosition == -1) {
            for (int i = startIndex; i < (int)str.size(); i++) {
                integerPart.push_back(str[i] - '0');
            }
        } else {
            for (int i = startIndex; i < dotPosition; i++) {
                integerPart.push_back(str[i] - '0');
            }
            for (int i = dotPosition + 1; i < (int)str.size(); i++) {
                fractionalPart.push_back(str[i] - '0');
            }
        }

        if (integerPart.empty()) {
            integerPart.push_back(0);
        }

        removeLeadingZeros();
    }

    // Удаление ведущих нулей целой части
    void removeLeadingZeros() {
        while (integerPart.size() > 1 && integerPart[0] == 0) {
            integerPart.erase(integerPart.begin());
        }
    }

    // Удаление замыкающих нулей дробной части
    void removeTrailingZeros() {
        while (!fractionalPart.empty() && fractionalPart.back() == 0) {
            fractionalPart.pop_back();
        }
    }

    // Проверка на ноль
    bool isZero() const {
        for (int digit : integerPart) {
            if (digit != 0) return false;
        }
        for (int digit : fractionalPart) {
            if (digit != 0) return false;
        }
        return true;
    }

    // Преобразование в строку
    std::string toString() const {
        std::string result = "";
        if (negative && !isZero()) {
            result += "-";
        }
        for (int digit : integerPart) {
            result += (char)('0' + digit);
        }
        if (!fractionalPart.empty()) {
            result += ".";
            for (int digit : fractionalPart) {
                result += (char)('0' + digit);
            }
        }
        return result;
    }

    // Сравнение чисел по модулю
    int compareAbsolute(const BigFloat& other) const {
        if (integerPart.size() != other.integerPart.size()) {
            return (integerPart.size() > other.integerPart.size()) ? 1 : -1;
        }
        for (int i = 0; i < (int)integerPart.size(); i++) {
            if (integerPart[i] != other.integerPart[i]) {
                return (integerPart[i] > other.integerPart[i]) ? 1 : -1;
            }
        }
        int minFracLen = std::min(fractionalPart.size(), other.fractionalPart.size());
        for (int i = 0; i < minFracLen; i++) {
            if (fractionalPart[i] != other.fractionalPart[i]) {
                return (fractionalPart[i] > other.fractionalPart[i]) ? 1 : -1;
            }
        }
        if (fractionalPart.size() != other.fractionalPart.size()) {
            return (fractionalPart.size() > other.fractionalPart.size()) ? 1 : -1;
        }
        return 0;
    }

    // Операторы сравнения
    bool operator==(const BigFloat& other) const {
        if (isZero() && other.isZero()) return true;
        if (negative != other.negative) return false;
        return compareAbsolute(other) == 0;
    }

    bool operator<(const BigFloat& other) const {
        if (isZero() && other.isZero()) return false;
        if (negative && !other.negative) return true;
        if (!negative && other.negative) return false;
        if (negative) {
            return compareAbsolute(other) > 0;
        } else {
            return compareAbsolute(other) < 0;
        }
    }

    bool operator>(const BigFloat& other) const  { return other < *this; }
    bool operator<=(const BigFloat& other) const { return !(other < *this); }
    bool operator>=(const BigFloat& other) const { return !(*this < other); }

    // Перегрузка оператора вывода
    friend std::ostream& operator<<(std::ostream& out, const BigFloat& num) {
        out << num.toString();
        return out;
    }

    // Объявления арифметических методов
    static BigFloat addAbsolute(const BigFloat& a, const BigFloat& b);
    static BigFloat subtractAbsolute(const BigFloat& a, const BigFloat& b);

    BigFloat operator+(const BigFloat& other) const;
    BigFloat operator-(const BigFloat& other) const;
    BigFloat operator-() const;
    BigFloat operator*(const BigFloat& other) const;
    BigFloat operator/(const BigFloat& other) const;

    static BigFloat divide(const BigFloat& numerator, const BigFloat& denominator, int precision);
    static BigFloat divideByTwo(const BigFloat& value);
    static BigFloat sqrt(const BigFloat& value);
};

// Подключение реализаций методов
#include "BigFloat_arith.hpp"
#include "BigFloat_div.hpp"