#pragma once

// Сложение по модулю
inline BigFloat BigFloat::addAbsolute(const BigFloat& a, const BigFloat& b) {
    BigFloat result;
    result.integerPart.clear();
    result.fractionalPart.clear();

    // Выравнивание дробных частей
    int fracLen = std::max(a.fractionalPart.size(), b.fractionalPart.size());
    std::vector<int> fracA = a.fractionalPart;
    std::vector<int> fracB = b.fractionalPart;
    while ((int)fracA.size() < fracLen) fracA.push_back(0);
    while ((int)fracB.size() < fracLen) fracB.push_back(0);

    // Сложение дробных частей с учетом переноса
    int carry = 0;
    for (int i = fracLen - 1; i >= 0; i--) {
        int sum = fracA[i] + fracB[i] + carry;
        carry = sum / 10;
        result.fractionalPart.push_back(sum % 10);
    }
    std::reverse(result.fractionalPart.begin(), result.fractionalPart.end());

    // Сложение целых частей с учетом переноса
    int intLenA = a.integerPart.size();
    int intLenB = b.integerPart.size();
    int maxIntLen = std::max(intLenA, intLenB);

    for (int i = 0; i < maxIntLen || carry != 0; i++) {
        int digitA = 0, digitB = 0;
        if (i < intLenA) digitA = a.integerPart[intLenA - 1 - i];
        if (i < intLenB) digitB = b.integerPart[intLenB - 1 - i];

        int sum = digitA + digitB + carry;
        carry = sum / 10;
        result.integerPart.push_back(sum % 10);
    }
    std::reverse(result.integerPart.begin(), result.integerPart.end());

    if (result.integerPart.empty()) result.integerPart.push_back(0);
    result.removeTrailingZeros();
    return result;
}

// Вычитание по модулю (условие: |a| >= |b|)
inline BigFloat BigFloat::subtractAbsolute(const BigFloat& a, const BigFloat& b) {
    BigFloat result;
    result.integerPart.clear();
    result.fractionalPart.clear();

    // Выравнивание дробных частей
    int fracLen = std::max(a.fractionalPart.size(), b.fractionalPart.size());
    std::vector<int> fracA = a.fractionalPart;
    std::vector<int> fracB = b.fractionalPart;
    while ((int)fracA.size() < fracLen) fracA.push_back(0);
    while ((int)fracB.size() < fracLen) fracB.push_back(0);

    // Вычитание дробных частей с учетом заема
    int borrow = 0;
    for (int i = fracLen - 1; i >= 0; i--) {
        int diff = fracA[i] - fracB[i] - borrow;
        if (diff < 0) {
            diff += 10;
            borrow = 1;
        } else {
            borrow = 0;
        }
        result.fractionalPart.push_back(diff);
    }
    std::reverse(result.fractionalPart.begin(), result.fractionalPart.end());

    // Вычитание целых частей с учетом заема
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

// Сложение с учетом знаков
inline BigFloat BigFloat::operator+(const BigFloat& other) const {
    BigFloat result;

    if (negative == other.negative) {
        result = addAbsolute(*this, other);
        result.negative = negative;
    } else {
        int cmp = compareAbsolute(other);
        if (cmp == 0) {
            return BigFloat(0);
        } else if (cmp > 0) {
            result = subtractAbsolute(*this, other);
            result.negative = negative;
        } else {
            result = subtractAbsolute(other, *this);
            result.negative = other.negative;
        }
    }

    if (result.isZero()) result.negative = false;
    return result;
}

// Вычитание
inline BigFloat BigFloat::operator-(const BigFloat& other) const {
    BigFloat negOther = other;
    negOther.negative = !other.negative;
    if (negOther.isZero()) negOther.negative = false;
    return *this + negOther;
}

// Унарный минус
inline BigFloat BigFloat::operator-() const {
    BigFloat result = *this;
    if (!result.isZero()) {
        result.negative = !result.negative;
    }
    return result;
}

// Умножение
inline BigFloat BigFloat::operator*(const BigFloat& other) const {
    // Определение знака результата
    bool resultNegative = (negative != other.negative);

    // Подготовка векторов без разделителя
    std::vector<int> digitsA = integerPart;
    digitsA.insert(digitsA.end(), fractionalPart.begin(), fractionalPart.end());
    int fracShiftA = fractionalPart.size();

    std::vector<int> digitsB = other.integerPart;
    digitsB.insert(digitsB.end(), other.fractionalPart.begin(), other.fractionalPart.end());
    int fracShiftB = other.fractionalPart.size();

    int totalFracLen = fracShiftA + fracShiftB;
    int lenA = digitsA.size();
    int lenB = digitsB.size();

    std::vector<int> productDigits(lenA + lenB, 0);

    // Поразрядное умножение
    for (int i = lenA - 1; i >= 0; i--) {
        for (int j = lenB - 1; j >= 0; j--) {
            int mul  = digitsA[i] * digitsB[j];
            int pos2 = i + j + 1;
            int pos1 = i + j;
            int sum  = mul + productDigits[pos2];
            productDigits[pos2] = sum % 10;
            productDigits[pos1] += sum / 10;
        }
    }

    // Удаление ведущих нулей результата умножения
    int startPos = 0;
    while (startPos < (int)productDigits.size() - 1 && productDigits[startPos] == 0) {
        startPos++;
    }
    std::vector<int> allDigits(productDigits.begin() + startPos, productDigits.end());

    // Формирование итогового числа и восстановление разделителя
    BigFloat result;
    result.integerPart.clear();
    result.fractionalPart.clear();
    result.negative = resultNegative;

    int totalDigits = allDigits.size();
    int intLen = totalDigits - totalFracLen;

    if (intLen <= 0) {
        result.integerPart.push_back(0);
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