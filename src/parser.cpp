#include "calc/parser.h"

#include <string>
#include <utility>

#include "calc/error.h"

namespace calc {

Parser::Parser(std::vector<Token> tokens) : tokens_(std::move(tokens)) {}

const Token& Parser::peek() const {
    return tokens_[pos_];
}

const Token& Parser::consume() {
    return tokens_[pos_++];
}

bool Parser::match(TokenType type) {
    if (peek().type != type) {
        return false;
    }
    ++pos_;
    return true;
}

std::unique_ptr<Expr> Parser::parse() {
    auto expression = parseExpression();
    if (peek().type != TokenType::End) {
        throw CalcError(ErrorCode::Syntax,
                        "unexpected token at position " + std::to_string(peek().position));
    }
    return expression;
}

std::unique_ptr<Expr> Parser::parseExpression() {
    auto left = parseTerm();
    while (peek().type == TokenType::Plus || peek().type == TokenType::Minus) {
        const char op = peek().type == TokenType::Plus ? '+' : '-';
        consume();
        auto right = parseTerm();
        left = std::make_unique<BinaryExpr>(op, std::move(left), std::move(right));
    }
    return left;
}

std::unique_ptr<Expr> Parser::parseTerm() {
    auto left = parseUnary();
    while (peek().type == TokenType::Star || peek().type == TokenType::Slash) {
        const char op = peek().type == TokenType::Star ? '*' : '/';
        consume();
        auto right = parseUnary();
        left = std::make_unique<BinaryExpr>(op, std::move(left), std::move(right));
    }
    return left;
}

std::unique_ptr<Expr> Parser::parseUnary() {
    if (match(TokenType::Minus)) {
        return std::make_unique<UnaryExpr>(parseUnary());
    }
    if (match(TokenType::Plus)) {
        return parseUnary();
    }
    return parsePower();
}

std::unique_ptr<Expr> Parser::parsePower() {
    auto base = parsePrimary();
    if (match(TokenType::Caret)) {
        auto exponent = parseUnary();
        return std::make_unique<BinaryExpr>('^', std::move(base), std::move(exponent));
    }
    return base;
}

std::unique_ptr<Expr> Parser::parsePrimary() {
    if (peek().type == TokenType::Number) {
        const double value = consume().number;
        return std::make_unique<NumberExpr>(value);
    }
    if (match(TokenType::LParen)) {
        auto expression = parseExpression();
        if (!match(TokenType::RParen)) {
            throw CalcError(ErrorCode::Syntax,
                            "missing ')' at position " + std::to_string(peek().position));
        }
        return expression;
    }
    throw CalcError(ErrorCode::Syntax,
                    "expected a number or '(' at position " + std::to_string(peek().position));
}

}  // namespace calc
