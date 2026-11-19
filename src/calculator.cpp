#include "calc/calculator.h"

#include "calc/lexer.h"
#include "calc/parser.h"

namespace calc {

double Calculator::evaluate(std::string_view expression) const {
    Lexer lexer(expression);
    Parser parser(lexer.tokenize());
    const auto tree = parser.parse();
    return tree->evaluate();
}

}  // namespace calc
