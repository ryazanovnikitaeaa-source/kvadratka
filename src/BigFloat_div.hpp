#pragma once

// Деление на 2
inline BigFloat BigFloat::divideByTwo(const BigFloat& value) {
    // Формирование единого вектора с маркером разделителя (-1)
    std::vector<int> allDigits;
    for (int d : value.integerPart)    allDigits.push_back(d);
    allDigits.push_back(-1);
    for (int d : value.fractionalPart) allDigits.push_back(d);

    // Дополнение нулями для поддержания точности
    for (int i = 0; i < SQRT_PRECISION + 5; i++) allDigits.push_back(0);

    BigFloat result;
    result.integerPart.clear();
    result.fractionalPart.clear();
    result.negative = value.negative;

    bool inFrac = false;
    int remainder = 0;

    // Поразрядное деление
    for (int i = 0; i < (int)allDigits.size(); i++) {
        if (allDigits[i] == -1) {
            inFrac = true;
            continue;
        }
        int cur = remainder * 10 + allDigits[i];
        int digit = cur / 2;
        remainder = cur % 2;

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

// Деление с заданной точностью
inline BigFloat BigFloat::divide(const BigFloat& numerator,
                                 const BigFloat& denominator,
                                 int precision) {
    if (denominator.isZero()) {
        throw std::runtime_error("Деление на ноль");
    }

    // Определение знака результата
    bool resultNegative = (numerator.negative != denominator.negative);

    BigFloat num = numerator;   num.negative = false;
    BigFloat den = denominator; den.negative = false;

    int numFrac = num.fractionalPart.size();
    int denFrac = den.fractionalPart.size();

    // Формирование векторов без разделителей
    std::vector<int> numDigits = num.integerPart;
    numDigits.insert(numDigits.end(), num.fractionalPart.begin(), num.fractionalPart.end());

    std::vector<int> denDigits = den.integerPart;
    denDigits.insert(denDigits.end(), den.fractionalPart.begin(), den.fractionalPart.end());

    // Корректировка разрядности числителя
    int extraZeros = denFrac - numFrac + precision + 2;
    if (extraZeros < 0) extraZeros = 0;
    for (int i = 0; i < extraZeros; i++) numDigits.push_back(0);

    while (numDigits.size() > 1 && numDigits[0] == 0) numDigits.erase(numDigits.begin());
    while (denDigits.size() > 1 && denDigits[0] == 0) denDigits.erase(denDigits.begin());

    int pointShift = numFrac - denFrac + extraZeros;

    std::vector<int> quotientDigits;
    std::vector<int> remainder;

    // Цикл деления
    for (int i = 0; i < (int)numDigits.size(); i++) {
        remainder.push_back(numDigits[i]);
        while (remainder.size() > 1 && remainder[0] == 0) remainder.erase(remainder.begin());

        int q = 0;
        for (int digit = 9; digit >= 1; digit--) {

            std::vector<int> product(denDigits.size() + 1, 0);
            int carry = 0;
            for (int j = (int)denDigits.size() - 1; j >= 0; j--) {
                int mul = denDigits[j] * digit + carry;
                product[j+1] = mul % 10;
                carry = mul / 10;
            }
            product[0] = carry;
            while (product.size() > 1 && product[0] == 0) product.erase(product.begin());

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
                while (product.size() < remainder.size()) product.insert(product.begin(), 0);

                int borrow = 0;
                for (int j = (int)remainder.size() - 1; j >= 0; j--) {
                    int diff = remainder[j] - product[j] - borrow;
                    if (diff < 0) { diff += 10; borrow = 1; }
                    else borrow = 0;
                    remainder[j] = diff;
                }
                while (remainder.size() > 1 && remainder[0] == 0) remainder.erase(remainder.begin());
                break;
            }
        }
        quotientDigits.push_back(q);
    }

    // Формирование итогового числа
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
        for (int i = 0; i < intPartLen; i++)
            result.integerPart.push_back(quotientDigits[i]);
        for (int i = intPartLen; i < (int)quotientDigits.size(); i++)
            result.fractionalPart.push_back(quotientDigits[i]);
    }

    if (result.integerPart.empty()) result.integerPart.push_back(0);
    result.removeLeadingZeros();
    if ((int)result.fractionalPart.size() > precision) result.fractionalPart.resize(precision);
    result.removeTrailingZeros();
    if (result.isZero()) result.negative = false;
    return result;
}

// Оператор деления
inline BigFloat BigFloat::operator/(const BigFloat& other) const {
    return divide(*this, other, SQRT_PRECISION);
}

// Вычисление квадратного корня (метод Ньютона)
inline BigFloat BigFloat::sqrt(const BigFloat& value) {
    if (value.isZero()) return BigFloat(0);
    if (value.negative) {
        throw std::runtime_error("Извлечение квадратного корня из отрицательного числа");
    }

    // Инициализация начального приближения
    BigFloat one(1);
    BigFloat x;
    if (value < one) {
        x = one;
    } else {
        x = divideByTwo(value);
        if (x.isZero()) x = one;
    }

    // Итерационный процесс
    for (int iteration = 0; iteration < 200; iteration++) {
        BigFloat divided = divide(value, x, SQRT_PRECISION + 10);
        BigFloat sum = x + divided;
        BigFloat x_new = divideByTwo(sum);

        BigFloat x_cmp = x_new;
        if ((int)x_cmp.fractionalPart.size() > SQRT_PRECISION)
            x_cmp.fractionalPart.resize(SQRT_PRECISION);
        x_cmp.removeTrailingZeros();

        BigFloat x_prev_cmp = x;
        if ((int)x_prev_cmp.fractionalPart.size() > SQRT_PRECISION)
            x_prev_cmp.fractionalPart.resize(SQRT_PRECISION);
        x_prev_cmp.removeTrailingZeros();

        bool converged = (x_cmp.toString() == x_prev_cmp.toString());
        x = x_new;
        if (converged) break;
    }

    // Финализация результата
    if ((int)x.fractionalPart.size() > SQRT_PRECISION)
        x.fractionalPart.resize(SQRT_PRECISION);
    x.removeTrailingZeros();
    return x;
}