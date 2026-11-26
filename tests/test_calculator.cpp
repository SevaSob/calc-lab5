#include <cmath>
#include <iostream>
#include <string>

#include "calc/calculator.h"
#include "calc/error.h"

namespace {

int failures = 0;

void expectNear(const std::string& expression, double expected) {
    const calc::Calculator calculator;
    try {
        const double actual = calculator.evaluate(expression);
        if (std::abs(actual - expected) > 1e-9) {
            std::cerr << "FAIL: " << expression << " = " << actual << ", expected " << expected
                      << '\n';
            ++failures;
        }
    } catch (const std::exception& error) {
        std::cerr << "FAIL: " << expression << " threw: " << error.what() << '\n';
        ++failures;
    }
}

void expectError(const std::string& expression, calc::ErrorCode expected) {
    const calc::Calculator calculator;
    try {
        const double value = calculator.evaluate(expression);
        std::cerr << "FAIL: " << expression << " returned " << value << ", expected error "
                  << calc::errorCodeName(expected) << '\n';
        ++failures;
    } catch (const calc::CalcError& error) {
        if (error.code() != expected) {
            std::cerr << "FAIL: " << expression << " error " << calc::errorCodeName(error.code())
                      << ", expected " << calc::errorCodeName(expected) << '\n';
            ++failures;
        }
    } catch (const std::exception& error) {
        std::cerr << "FAIL: " << expression << " threw non-calc error: " << error.what() << '\n';
        ++failures;
    }
}

}  // namespace

int main() {
    expectNear("1 + 2 * 3", 7.0);
    expectNear("(1 + 2) * 3", 9.0);
    expectNear("-2 * 3", -6.0);
    expectNear("2 * -3", -6.0);
    expectNear("10 / 4", 2.5);
    expectNear("2--3", 5.0);
    expectNear("2 - -3", 5.0);
    expectNear("((2))", 2.0);
    expectNear(".5 + 0.5", 1.0);
    expectNear("  1.5\t+\n2.5 ", 4.0);
    expectNear("1 / 3", 1.0 / 3.0);
    expectNear("100 / 10 / 5", 2.0);
    expectNear("10 - 3 - 2", 5.0);
    expectNear("+5", 5.0);
    expectNear("2^3", 8.0);
    expectNear("2^3^2", 512.0);
    expectNear("-2^2", -4.0);
    expectNear("(-2)^2", 4.0);
    expectNear("2^-3", 0.125);
    expectNear("9^0.5", 3.0);
    expectNear("2 * 3^2", 18.0);
    expectError("9^9999", calc::ErrorCode::Overflow);

    expectError("1 / 0", calc::ErrorCode::DivisionByZero);
    expectError("2 +", calc::ErrorCode::Syntax);
    expectError("1.2.3", calc::ErrorCode::Syntax);
    expectError("", calc::ErrorCode::Syntax);
    expectError("abc", calc::ErrorCode::UnknownCharacter);
    expectError("()", calc::ErrorCode::Syntax);
    expectError("(1 + 2", calc::ErrorCode::Syntax);
    expectError("1 + 2)", calc::ErrorCode::Syntax);

    if (failures != 0) {
        std::cerr << failures << " test(s) failed\n";
        return 1;
    }
    std::cout << "all tests passed\n";
    return 0;
}
