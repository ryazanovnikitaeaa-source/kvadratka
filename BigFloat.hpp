#pragma once
// BigFloat.hpp — класс для работы с большими вещественными числами
// Числа хранятся в виде двух частей: целой и дробной, каждая — вектор цифр.
// Например, число -123.456 хранится как:
//   negative = true
//   integerPart = {1, 2, 3}   (от старшего к младшему)
//   fractionalPart = {4, 5, 6} (от точки вправо)

#include <vector>
#include <string>
#include <iostream>
#include <algorithm>
#include <stdexcept>

class BigFloat {
public:
    // Знак числа: true = отрицательное, false = положительное
    bool negative;

    // Целая часть числа (цифры от старшего разряда к младшему)
    // Например, для 123 здесь будет {1, 2, 3}
    std::vector<int> integerPart;

    // Дробная часть числа (цифры после точки)
    // Например, для .456 здесь будет {4, 5, 6}
    std::vector<int> fractionalPart;

    // Конструктор по умолчанию — создаём ноль
    BigFloat() : negative(false) {
        integerPart.push_back(0);
    }

    // Конструктор из строки, например "3.14" или "-2.5"
    BigFloat(const std::string& str) {
        fromString(str);
    }

    // Конструктор из обычного int
    BigFloat(int value) {
        negative = (value < 0);
        if (value < 0) value = -value;
        if (value == 0) {
            integerPart.push_back(0);
        } else {
            // Разбираем число по цифрам (получаем в обратном порядке, потом разворачиваем)
            std::vector<int> reversed;
            while (value > 0) {
                reversed.push_back(value % 10);
                value /= 10;
            }
            // Разворачиваем, чтобы старший разряд был первым
            for (int i = (int)reversed.size() - 1; i >= 0; i--) {
                integerPart.push_back(reversed[i]);
            }
        }
    }


    // Разбор строки в число
 
    void fromString(const std::string& str) {
        negative = false;
        integerPart.clear();
        fractionalPart.clear();

        int startIndex = 0;

        // Проверяем знак числа
        if (str[0] == '-') {
            negative = true;
            startIndex = 1;
        } else if (str[0] == '+') {
            startIndex = 1;
        }

        // Ищем точку в строке
        int dotPosition = -1;
        for (int i = startIndex; i < (int)str.size(); i++) {
            if (str[i] == '.') {
                dotPosition = i;
                break;
            }
        }

        if (dotPosition == -1) {
            // Точки нет — всё число целое
            for (int i = startIndex; i < (int)str.size(); i++) {
                integerPart.push_back(str[i] - '0');
            }
        } else {
            // Есть точка — делим на целую и дробную части
            for (int i = startIndex; i < dotPosition; i++) {
                integerPart.push_back(str[i] - '0');
            }
            for (int i = dotPosition + 1; i < (int)str.size(); i++) {
                fractionalPart.push_back(str[i] - '0');
            }
        }

        // Если целая часть пуста, добавляем ноль
        if (integerPart.empty()) {
            integerPart.push_back(0);
        }

        // Убираем ведущие нули в целой части
        removeLeadingZeros();
    }

  
    // Вспомогательные функции
 

    // Убираем лишние нули в начале целой части
    void removeLeadingZeros() {
        while (integerPart.size() > 1 && integerPart[0] == 0) {
            integerPart.erase(integerPart.begin());
        }
    }

    // Убираем лишние нули в конце дробной части
    void removeTrailingZeros() {
        while (!fractionalPart.empty() && fractionalPart.back() == 0) {
            fractionalPart.pop_back();
        }
    }

    // Проверяем, равно ли число нулю
    bool isZero() const {
        // Число ноль если вся целая часть — один ноль и дробной части нет
        if (integerPart.size() == 1 && integerPart[0] == 0 && fractionalPart.empty()) {
            return true;
        }
        // Или если все цифры нули
        for (int digit : integerPart) {
            if (digit != 0) return false;
        }
        for (int digit : fractionalPart) {
            if (digit != 0) return false;
        }
        return true;
    }

    // Преобразовать в строку для вывода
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

   
    // Сравнение модулей (без знака)
    // Возвращает: 1 если |this| > |other|, -1 если меньше, 0 если равны
  
    int compareAbsolute(const BigFloat& other) const {
        // Сначала сравниваем длины целых частей
        if (integerPart.size() != other.integerPart.size()) {
            return (integerPart.size() > other.integerPart.size()) ? 1 : -1;
        }

        // Длины целых частей равны — сравниваем цифру за цифрой
        for (int i = 0; i < (int)integerPart.size(); i++) {
            if (integerPart[i] != other.integerPart[i]) {
                return (integerPart[i] > other.integerPart[i]) ? 1 : -1;
            }
        }

        // Целые части равны — сравниваем дробные
        int minFracLen = std::min(fractionalPart.size(), other.fractionalPart.size());
        for (int i = 0; i < minFracLen; i++) {
            if (fractionalPart[i] != other.fractionalPart[i]) {
                return (fractionalPart[i] > other.fractionalPart[i]) ? 1 : -1;
            }
        }

        // Совпали все общие цифры — более длинная дробная часть больше
        if (fractionalPart.size() != other.fractionalPart.size()) {
            return (fractionalPart.size() > other.fractionalPart.size()) ? 1 : -1;
        }

        return 0; // Числа равны по модулю
    }


    // Сложение модулей (складываем как положительные числа)
    // выравниваем дробные части по длине, потом складываем справа налево

    static BigFloat addAbsolute(const BigFloat& a, const BigFloat& b) {
        BigFloat result;
        result.integerPart.clear();
        result.fractionalPart.clear();

        // Выравниваем дробные части: дополняем нулями справа
        int fracLen = std::max(a.fractionalPart.size(), b.fractionalPart.size());
        std::vector<int> fracA = a.fractionalPart;
        std::vector<int> fracB = b.fractionalPart;
        while ((int)fracA.size() < fracLen) fracA.push_back(0);
        while ((int)fracB.size() < fracLen) fracB.push_back(0);

        // Складываем дробные части справа налево, запоминаем перенос
        int carry = 0; // перенос в следующий разряд
        for (int i = fracLen - 1; i >= 0; i--) {
            int sum = fracA[i] + fracB[i] + carry;
            carry = sum / 10; // тут мы переносим разряд если сумма >= 10
            result.fractionalPart.push_back(sum % 10);
        }
        // Дробная часть записана в обратном порядке — разворачиваем
        std::reverse(result.fractionalPart.begin(), result.fractionalPart.end());

        // Складываем целые части справа налево
        int intLenA = a.integerPart.size();
        int intLenB = b.integerPart.size();
        int maxIntLen = std::max(intLenA, intLenB);

        for (int i = 0; i < maxIntLen || carry != 0; i++) {
            int digitA = 0, digitB = 0;
            // Берём цифру с конца (с права)
            if (i < intLenA) digitA = a.integerPart[intLenA - 1 - i];
            if (i < intLenB) digitB = b.integerPart[intLenB - 1 - i];

            int sum = digitA + digitB + carry;
            carry = sum / 10;
            result.integerPart.push_back(sum % 10);
        }
        // Целая часть тоже в обратном порядке — разворачиваем
        std::reverse(result.integerPart.begin(), result.integerPart.end());

        if (result.integerPart.empty()) result.integerPart.push_back(0);

        result.removeTrailingZeros();
        return result;
    }

 
    // Вычитание модулей: a - b, при условии что |a| >= |b|
 
    static BigFloat subtractAbsolute(const BigFloat& a, const BigFloat& b) {
        BigFloat result;
        result.integerPart.clear();
        result.fractionalPart.clear();

        // Выравниваем дробные части
        int fracLen = std::max(a.fractionalPart.size(), b.fractionalPart.size());
        std::vector<int> fracA = a.fractionalPart;
        std::vector<int> fracB = b.fractionalPart;
        while ((int)fracA.size() < fracLen) fracA.push_back(0);
        while ((int)fracB.size() < fracLen) fracB.push_back(0);

        int borrow = 0; // заём из следующего разряда
        // Вычитаем дробные части справа налево
        for (int i = fracLen - 1; i >= 0; i--) {
            int diff = fracA[i] - fracB[i] - borrow;
            if (diff < 0) {
                diff += 10; // тут берём заём из следующего разряда
                borrow = 1;
            } else {
                borrow = 0;
            }
            result.fractionalPart.push_back(diff);
        }
        std::reverse(result.fractionalPart.begin(), result.fractionalPart.end());

        // Вычитаем целые части справа налево
        int intLenA = a.integerPart.size();
        int intLenB = b.integerPart.size();
        int maxIntLen = std::max(intLenA, intLenB);

        for (int i = 0; i < maxIntLen; i++) {
            int digitA = 0, digitB = 0;
            if (i < intLenA) digitA = a.integerPart[intLenA - 1 - i];
            if (i < intLenB) digitB = b.integerPart[intLenB - 1 - i];

            int diff = digitA - digitB - borrow;
            if (diff < 0) {
                diff += 10;
                borrow = 1;
            } else {
                borrow = 0;
            }
            result.integerPart.push_back(diff);
        }
        std::reverse(result.integerPart.begin(), result.integerPart.end());

        if (result.integerPart.empty()) result.integerPart.push_back(0);

        result.removeLeadingZeros();
        result.removeTrailingZeros();
        return result;
    }

  
    // Оператор сложения (+)
  
    BigFloat operator+(const BigFloat& other) const {
        BigFloat result;

        if (negative == other.negative) {
            // Знаки одинаковые — просто складываем модули
            result = addAbsolute(*this, other);
            result.negative = negative;
        } else {
            // Знаки разные — вычитаем меньший из большего
            int cmp = compareAbsolute(other);
            if (cmp == 0) {
                return BigFloat(0); // числа равны по модулю → результат ноль
            } else if (cmp > 0) {
                // |this| > |other|: вычитаем other из this
                result = subtractAbsolute(*this, other);
                result.negative = negative;
            } else {
                // |other| > |this|: вычитаем this из other
                result = subtractAbsolute(other, *this);
                result.negative = other.negative;
            }
        }

        if (result.isZero()) result.negative = false;
        return result;
    }

  
    // Оператор вычитания (-)

    BigFloat operator-(const BigFloat& other) const {
        // Вычитание — это прибавление числа с противоположным знаком
        BigFloat negOther = other;
        negOther.negative = !other.negative;
        if (negOther.isZero()) negOther.negative = false;
        return *this + negOther;
    }

    // Унарный минус
    BigFloat operator-() const {
        BigFloat result = *this;
        if (!result.isZero()) {
            result.negative = !result.negative;
        }
        return result;
    }

  
    // Умножение (столбиком)

    BigFloat operator*(const BigFloat& other) const {
        // Определяем знак результата
        bool resultNegative = (negative != other.negative);

        // Объединяем все цифры в одну строку (без точки), запоминаем позицию точки
        // Это нужно, чтобы умножать как целые числа, а потом расставить точку
        std::vector<int> digitsA = integerPart;
        digitsA.insert(digitsA.end(), fractionalPart.begin(), fractionalPart.end());
        int fracShiftA = fractionalPart.size(); // сколько знаков после точки в this

        std::vector<int> digitsB = other.integerPart;
        digitsB.insert(digitsB.end(), other.fractionalPart.begin(), other.fractionalPart.end());
        int fracShiftB = other.fractionalPart.size(); // сколько знаков после точки в other

        int totalFracLen = fracShiftA + fracShiftB; // итоговое количество знаков после точки

        // Результат умножения — вектор цифр размером lenA + lenB
        int lenA = digitsA.size();
        int lenB = digitsB.size();
        std::vector<int> productDigits(lenA + lenB, 0);

        // Умножаем столбиком: каждую цифру A на каждую цифру B
        for (int i = lenA - 1; i >= 0; i--) {
            for (int j = lenB - 1; j >= 0; j--) {
                int mul = digitsA[i] * digitsB[j];
                int pos1 = i + j;       // позиция старшего разряда произведения
                int pos2 = i + j + 1;   // позиция младшего разряда
                int sum = mul + productDigits[pos2];
                productDigits[pos2] = sum % 10;
                productDigits[pos1] += sum / 10; // тут переносим разряд
            }
        }

        // Убираем ведущие нули
        int startPos = 0;
        while (startPos < (int)productDigits.size() - 1 && productDigits[startPos] == 0) {
            startPos++;
        }

        // Разделяем целую и дробную части по totalFracLen
        std::vector<int> allDigits(productDigits.begin() + startPos, productDigits.end());

        BigFloat result;
        result.integerPart.clear();
        result.fractionalPart.clear();
        result.negative = resultNegative;

        int totalDigits = allDigits.size();
        int intLen = totalDigits - totalFracLen;

        if (intLen <= 0) {
            // Вся часть дробная (например 0.01 * 0.01 = 0.0001)
            result.integerPart.push_back(0);
            // Добавляем ведущие нули в дробную часть
            for (int i = 0; i < -intLen; i++) {
                result.fractionalPart.push_back(0);
            }
            for (int digit : allDigits) {
                result.fractionalPart.push_back(digit);
            }
        } else {
            for (int i = 0; i < intLen; i++) {
                result.integerPart.push_back(allDigits[i]);
            }
            for (int i = intLen; i < totalDigits; i++) {
                result.fractionalPart.push_back(allDigits[i]);
            }
        }

        if (result.integerPart.empty()) result.integerPart.push_back(0);
        result.removeLeadingZeros();
        result.removeTrailingZeros();
        if (result.isZero()) result.negative = false;
        return result;
    }

  
    // Сравнение (operator<, operator>, operator==)

    bool operator==(const BigFloat& other) const {
        if (isZero() && other.isZero()) return true;
        if (negative != other.negative) return false;
        return compareAbsolute(other) == 0;
    }

    bool operator<(const BigFloat& other) const {
        if (isZero() && other.isZero()) return false;
        if (negative && !other.negative) return true;
        if (!negative && other.negative) return false;
        // Оба одного знака
        if (negative) {
            // Оба отрицательные: меньше тот, у кого больше модуль
            return compareAbsolute(other) > 0;
        } else {
            return compareAbsolute(other) < 0;
        }
    }

    bool operator>(const BigFloat& other) const {
        return other < *this;
    }

    bool operator<=(const BigFloat& other) const {
        return !(other < *this);
    }

    bool operator>=(const BigFloat& other) const {
        return !(*this < other);
    }


    // Извлечение квадратного корня методом Ньютона
    // Нам нужна эта функция для подсчёта sqrt(discriminant)
  
    // Точность вычисления — количество знаков после запятой
    static const int SQRT_PRECISION = 20;

    // Вычисление квадратного корня методом последовательных приближений Ньютона:
    // x_{n+1} = (x_n + S / x_n) / 2
    // Где S — число под корнем, x_n — текущее приближение
    static BigFloat sqrt(const BigFloat& value) {
        if (value.isZero()) return BigFloat(0);
        if (value.negative) {
            throw std::runtime_error("Квадратный корень из отрицательного числа");
        }

        // Начальное приближение: для чисел >= 1 начинаем с value/2, для маленьких — с 1
        BigFloat one(1);
        BigFloat x;
        if (value < one) {
            x = one;
        } else {
            x = divideByTwo(value);
            if (x.isZero()) x = one;
        }

        // Метод Ньютона: x_{n+1} = (x_n + value / x_n) / 2
        // Квадратично сходится — 200 итераций с запасом
        // Признак сходимости: строка нового приближения совпадает со старым
        // (т.е. точность перестала расти)
        for (int iteration = 0; iteration < 200; iteration++) {
            BigFloat divided = divide(value, x, SQRT_PRECISION + 10);
            BigFloat sum = x + divided;
            BigFloat x_new = divideByTwo(sum);

            // Обрезаем оба до нужной точности для сравнения
            BigFloat x_cmp = x_new;
            if ((int)x_cmp.fractionalPart.size() > SQRT_PRECISION) {
                x_cmp.fractionalPart.resize(SQRT_PRECISION);
            }
            x_cmp.removeTrailingZeros();

            BigFloat x_prev_cmp = x;
            if ((int)x_prev_cmp.fractionalPart.size() > SQRT_PRECISION) {
                x_prev_cmp.fractionalPart.resize(SQRT_PRECISION);
            }
            x_prev_cmp.removeTrailingZeros();

            // Если строковые представления совпали — сошлись
            bool converged = (x_cmp.toString() == x_prev_cmp.toString());

            x = x_new;
            if (converged) break;
        }

        // Обрезаем до нужной точности
        if ((int)x.fractionalPart.size() > SQRT_PRECISION) {
            x.fractionalPart.resize(SQRT_PRECISION);
        }
        x.removeTrailingZeros();
        return x;
    }

   
    // Деление на 2 (простой частный случай, нужен для sqrt)

    static BigFloat divideByTwo(const BigFloat& value) {
        // Объединяем все цифры в один вектор, делим на 2 столбиком
        std::vector<int> allDigits;
        for (int d : value.integerPart) allDigits.push_back(d);
        allDigits.push_back(-1); // маркер точки (используем -1 как разделитель)
        for (int d : value.fractionalPart) allDigits.push_back(d);

        // Добавляем запасные нули для точности
        for (int i = 0; i < SQRT_PRECISION + 5; i++) allDigits.push_back(0);

        BigFloat result;
        result.integerPart.clear();
        result.fractionalPart.clear();
        result.negative = value.negative;

        bool inFrac = false;
        int remainder = 0;

        for (int i = 0; i < (int)allDigits.size(); i++) {
            if (allDigits[i] == -1) {
                inFrac = true;
                continue;
            }
            int cur = remainder * 10 + allDigits[i];
            int digit = cur / 2;
            remainder = cur % 2; // тут остаток переходит в следующий разряд

            if (!inFrac) {
                result.integerPart.push_back(digit);
            } else {
                result.fractionalPart.push_back(digit);
            }
        }

        if (result.integerPart.empty()) result.integerPart.push_back(0);
        result.removeLeadingZeros();
        if ((int)result.fractionalPart.size() > SQRT_PRECISION) {
            result.fractionalPart.resize(SQRT_PRECISION);
        }
        result.removeTrailingZeros();
        if (result.isZero()) result.negative = false;
        return result;
    }

    // ===============================
    // Деление двух BigFloat с заданной точностью (знаков после запятой)
    // Используем метод длинного деления (как в школе "уголком")
    // ===============================
    static BigFloat divide(const BigFloat& numerator, const BigFloat& denominator, int precision) {
        if (denominator.isZero()) {
            throw std::runtime_error("Деление на ноль!");
        }

        bool resultNegative = (numerator.negative != denominator.negative);

        // Работаем с модулями
        BigFloat num = numerator;
        num.negative = false;
        BigFloat den = denominator;
        den.negative = false;

        // Переводим оба числа в целые (умножаем на 10^k пока дробная часть не исчезнет)
        // Это позволяет нам делить как целые числа
        int numFrac = num.fractionalPart.size();
        int denFrac = den.fractionalPart.size();

        // Собираем все цифры числителя и знаменателя
        std::vector<int> numDigits = num.integerPart;
        numDigits.insert(numDigits.end(), num.fractionalPart.begin(), num.fractionalPart.end());
        std::vector<int> denDigits = den.integerPart;
        denDigits.insert(denDigits.end(), den.fractionalPart.begin(), den.fractionalPart.end());

        // Добавляем нули к числителю для получения нужной точности
        int extraZeros = denFrac - numFrac + precision + 2;
        if (extraZeros < 0) extraZeros = 0;
        for (int i = 0; i < extraZeros; i++) numDigits.push_back(0);

        // Убираем ведущие нули
        while (numDigits.size() > 1 && numDigits[0] == 0) numDigits.erase(numDigits.begin());
        while (denDigits.size() > 1 && denDigits[0] == 0) denDigits.erase(denDigits.begin());

        // Пересчитываем сдвиг точки
        // После умножения числителя на 10^numFrac и знаменателя на 10^denFrac,
        // результат нужно разделить на 10^(numFrac - denFrac + extraZeros - precision)
        // Но проще просто считать позицию точки
        int pointShift = numFrac - denFrac + extraZeros; // сколько знаков будет после точки в результате

        // Выполняем длинное деление
        std::vector<int> quotientDigits;
        std::vector<int> remainder; // текущий остаток

        for (int i = 0; i < (int)numDigits.size(); i++) {
            // Сносим следующую цифру числителя к остатку
            remainder.push_back(numDigits[i]);

            // Убираем ведущие нули остатка
            while (remainder.size() > 1 && remainder[0] == 0) remainder.erase(remainder.begin());

            // Подбираем цифру частного (от 0 до 9)
            // Ищем максимальную q такую что denDigits * q <= remainder
            int q = 0;
            for (int digit = 9; digit >= 1; digit--) {
                // Умножаем denDigits на digit
                std::vector<int> product(denDigits.size() + 1, 0);
                int carry = 0;
                for (int j = (int)denDigits.size() - 1; j >= 0; j--) {
                    int mul = denDigits[j] * digit + carry;
                    product[j + 1] = mul % 10;
                    carry = mul / 10;
                }
                product[0] = carry;

                // Убираем ведущие нули
                while (product.size() > 1 && product[0] == 0) product.erase(product.begin());

                // Сравниваем product с remainder
                bool lessOrEqual = false;
                if (product.size() < remainder.size()) {
                    lessOrEqual = true;
                } else if (product.size() == remainder.size()) {
                    lessOrEqual = true;
                    for (int j = 0; j < (int)product.size(); j++) {
                        if (product[j] > remainder[j]) { lessOrEqual = false; break; }
                        if (product[j] < remainder[j]) break;
                    }
                }

                if (lessOrEqual) {
                    q = digit;
                    // Вычитаем product из remainder
                    // Для этого выравниваем длины
                    while (product.size() < remainder.size()) product.insert(product.begin(), 0);

                    int borrow = 0;
                    for (int j = (int)remainder.size() - 1; j >= 0; j--) {
                        int diff = remainder[j] - product[j] - borrow;
                        if (diff < 0) { diff += 10; borrow = 1; }
                        else borrow = 0;
                        remainder[j] = diff;
                    }
                    // Убираем ведущие нули
                    while (remainder.size() > 1 && remainder[0] == 0) remainder.erase(remainder.begin());
                    break;
                }
            }
            quotientDigits.push_back(q);
        }

        // Теперь расставляем точку: pointShift знаков с конца — дробная часть
        BigFloat result;
        result.integerPart.clear();
        result.fractionalPart.clear();
        result.negative = resultNegative;

        int intPartLen = (int)quotientDigits.size() - pointShift;
        if (intPartLen <= 0) {
            result.integerPart.push_back(0);
            for (int i = 0; i < -intPartLen; i++) result.fractionalPart.push_back(0);
            for (int d : quotientDigits) result.fractionalPart.push_back(d);
        } else {
            for (int i = 0; i < intPartLen; i++) result.integerPart.push_back(quotientDigits[i]);
            for (int i = intPartLen; i < (int)quotientDigits.size(); i++) result.fractionalPart.push_back(quotientDigits[i]);
        }

        if (result.integerPart.empty()) result.integerPart.push_back(0);
        result.removeLeadingZeros();
        if ((int)result.fractionalPart.size() > precision) result.fractionalPart.resize(precision);
        result.removeTrailingZeros();
        if (result.isZero()) result.negative = false;
        return result;
    }

    // Оператор деления (используем точность по умолчанию)
    BigFloat operator/(const BigFloat& other) const {
        return divide(*this, other, SQRT_PRECISION);
    }

    // Вывод числа в поток
    friend std::ostream& operator<<(std::ostream& out, const BigFloat& num) {
        out << num.toString();
        return out;
    }
};
