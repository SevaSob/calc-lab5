#include "calc/ast.h"

#include <cmath>
#include <string>
#include <utility>

#include "calc/error.h"

namespace calc {

NumberExpr::NumberExpr(double value) : value_(value) {}

double NumberExpr::evaluate() const {
    return value_;
}

UnaryExpr::UnaryExpr(std::unique_ptr<Expr> operand) : operand_(std::move(operand)) {}

double UnaryExpr::evaluate() const {
    return -operand_->evaluate();
}

BinaryExpr::BinaryExpr(char op, std::unique_ptr<Expr> left, std::unique_ptr<Expr> right)
    : op_(op), left_(std::move(left)), right_(std::move(right)) {}

double BinaryExpr::evaluate() const {
    const double left = left_->evaluate();
    const double right = right_->evaluate();
    double result = 0.0;

    switch (op_) {
    case '+':
        result = left + right;
        break;
    case '-':
        result = left - right;
        break;
    case '*':
        result = left * right;
        break;
    case '/':
        if (right == 0.0) {
            throw CalcError(ErrorCode::DivisionByZero, "division by zero");
        }
        result = left / right;
        break;
    case '^':
        result = std::pow(left, right);
        break;
    default:
        throw CalcError(ErrorCode::Syntax,
                        std::string("unknown operator '") + op_ + "'");
    }

    if (!std::isfinite(result)) {
        throw CalcError(ErrorCode::Overflow, "result is out of range for double");
    }
    return result;
}

}  // namespace calc
