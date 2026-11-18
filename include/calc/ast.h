#pragma once

#include <memory>

namespace calc {

class Expr {
public:
    virtual ~Expr() = default;
    virtual double evaluate() const = 0;
};

class NumberExpr final : public Expr {
public:
    explicit NumberExpr(double value);

    double evaluate() const override;

private:
    double value_;
};

class UnaryExpr final : public Expr {
public:
    explicit UnaryExpr(std::unique_ptr<Expr> operand);

    double evaluate() const override;

private:
    std::unique_ptr<Expr> operand_;
};

class BinaryExpr final : public Expr {
public:
    BinaryExpr(char op, std::unique_ptr<Expr> left, std::unique_ptr<Expr> right);

    double evaluate() const override;

private:
    char op_;
    std::unique_ptr<Expr> left_;
    std::unique_ptr<Expr> right_;
};

}  // namespace calc
