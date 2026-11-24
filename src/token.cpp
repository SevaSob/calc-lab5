#include "calc/token.h"

namespace calc {

const char* tokenTypeName(TokenType type) noexcept {
    switch (type) {
    case TokenType::Number:
        return "NUMBER";
    case TokenType::Plus:
        return "PLUS";
    case TokenType::Minus:
        return "MINUS";
    case TokenType::Star:
        return "STAR";
    case TokenType::Slash:
        return "SLASH";
    case TokenType::Caret:
        return "CARET";
    case TokenType::LParen:
        return "LPAREN";
    case TokenType::RParen:
        return "RPAREN";
    case TokenType::End:
        return "END";
    }
    return "UNKNOWN";
}

}  // namespace calc
