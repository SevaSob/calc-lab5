#pragma once

#include <cstddef>
#include <memory>
#include <vector>

#include "calc/ast.h"
#include "calc/token.h"

namespace calc {

class Parser {
public:
    explicit Parser(std::vector<Token> tokens);

    std::unique_ptr<Expr> parse();

private:
    const Token& peek() const;
    const Token& consume();
    bool match(TokenType type);

    std::unique_ptr<Expr> parseExpression();
    std::unique_ptr<Expr> parseTerm();
    std::unique_ptr<Expr> parseUnary();
    std::unique_ptr<Expr> parsePower();
    std::unique_ptr<Expr> parsePrimary();

    std::vector<Token> tokens_;
    std::size_t pos_ = 0;
};

}  // namespace calc
