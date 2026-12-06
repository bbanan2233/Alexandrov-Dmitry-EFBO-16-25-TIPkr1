#include "arithmetic.h"

#include <algorithm>

static QString readOperand(const QString &input, const QString &field, qint64 &value)
{
    const QString text = input.trimmed();
    if (text.isEmpty())
        return QStringLiteral("Заполните поле «%1».").arg(field);

    auto digits = text.cbegin();
    if (*digits == QLatin1Char('+') || *digits == QLatin1Char('-'))
        ++digits;

    const bool isDecimalInteger = digits != text.cend()
        && std::all_of(digits, text.cend(), [](QChar symbol) {
            return symbol >= QLatin1Char('0') && symbol <= QLatin1Char('9');
        });
    if (!isDecimalInteger)
        return QStringLiteral("Введите целое десятичное число в поле «%1».").arg(field);

    bool ok = false;
    value = text.toInt(&ok, 10);
    if (!ok)
        return QStringLiteral("Число в поле «%1» должно быть от −2147483648 до 2147483647.")
            .arg(field);

    return {};
}

Calculation calculate(const QString &firstText, const QString &secondText, Operation operation)
{
    qint64 first = 0;
    const QString firstError = readOperand(firstText, QStringLiteral("Первое число"), first);
    if (!firstError.isEmpty())
        return {{}, firstError};

    qint64 second = 0;
    const QString secondError = readOperand(secondText, QStringLiteral("Второе число"), second);
    if (!secondError.isEmpty())
        return {{}, secondError};

    switch (operation) {
    case Operation::Add:
        return {QString::number(first + second), {}};
    case Operation::Subtract:
        return {QString::number(first - second), {}};
    case Operation::Multiply:
        return {QString::number(first * second), {}};
    case Operation::Divide:
        if (second == 0)
            return {{}, QStringLiteral("Деление на ноль запрещено.")};
        return {QString::number(static_cast<double>(first) / static_cast<double>(second), 'g', 12), {}};
    }

    return {{}, QStringLiteral("Неизвестная операция.")};
}
