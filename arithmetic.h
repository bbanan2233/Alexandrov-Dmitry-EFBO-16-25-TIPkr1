#pragma once

#include <QString>

enum class Operation { Add, Subtract, Multiply, Divide };

struct Calculation {
    QString value;
    QString error;
};

Calculation calculate(const QString &firstText, const QString &secondText, Operation operation);
