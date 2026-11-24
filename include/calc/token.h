#pragma once

#include <cstddef>

namespace calc {

enum class TokenType {
    Number,
    Plus,
    Minus,
    Star,
    Slash,
    Caret,
    LParen,
    RParen,
    End,
};

struct Token {
    TokenType type = TokenType::End;
    double number = 0.0;
    std::size_t position = 0;
};

const char* tokenTypeName(TokenType type) noexcept;

}  // namespace calc
