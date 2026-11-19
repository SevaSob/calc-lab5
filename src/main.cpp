#include <iomanip>
#include <iostream>
#include <string>

#include "calc/calculator.h"
#include "calc/error.h"

namespace {

bool printResult(const calc::Calculator& calculator, const std::string& expression) {
    try {
        const double value = calculator.evaluate(expression);
        std::cout << expression << " = " << std::setprecision(12) << value << '\n';
        return true;
    } catch (const calc::CalcError& error) {
        std::cerr << "error[" << calc::errorCodeName(error.code()) << "]: " << error.what()
                  << '\n';
        return false;
    }
}

}  // namespace

int main(int argc, char** argv) {
    const calc::Calculator calculator;

    if (argc > 1) {
        bool ok = true;
        for (int i = 1; i < argc; ++i) {
            ok = printResult(calculator, argv[i]) && ok;
        }
        return ok ? 0 : 1;
    }

    std::cout << "calc 1.0 - type an expression, 'quit' to exit\n";
    std::string line;
    while (std::getline(std::cin, line)) {
        if (line == "quit" || line == "exit") {
            break;
        }
        if (!line.empty()) {
            printResult(calculator, line);
        }
    }
    return 0;
}
