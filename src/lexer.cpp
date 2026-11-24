#include "calc/lexer.h"

#include <cctype>
#include <cstdlib>
#include <string>

#include "calc/error.h"

namespace calc {
namespace {

bool isDigit(char ch) {
    return std::isdigit(static_cast<unsigned char>(ch)) != 0;
}

}  // namespace

Lexer::Lexer(std::string_view input) : input_(input) {}

std::vector<Token> Lexer::tokenize() const {
    std::vector<Token> tokens;
    std::size_t pos = 0;
    const std::size_t size = input_.size();

    while (pos < size) {
        const char ch = input_[pos];

        if (std::isspace(static_cast<unsigned char>(ch)) != 0) {
            ++pos;
            continue;
        }

        if (isDigit(ch) || ch == '.') {
            const std::size_t start = pos;
            bool hasDot = false;
            bool hasDigit = false;

            while (pos < size) {
                const char current = input_[pos];
                if (isDigit(current)) {
                    hasDigit = true;
                    ++pos;
                    continue;
                }
                if (current == '.' && !hasDot) {
                    hasDot = true;
                    ++pos;
                    continue;
                }
                break;
            }

            if (!hasDigit) {
                throw CalcError(ErrorCode::Syntax,
                                "expected a digit at position " + std::to_string(start));
            }
            if (pos < size && input_[pos] == '.') {
                throw CalcError(ErrorCode::Syntax,
                                "too many decimal points at position " + std::to_string(pos));
            }

            const std::string raw(input_.substr(start, pos - start));
            char* end = nullptr;
            const double value = std::strtod(raw.c_str(), &end);
            if (end == raw.c_str() || *end != '\0') {
                throw CalcError(ErrorCode::Syntax,
                                "bad number at position " + std::to_string(start));
            }

            tokens.push_back({TokenType::Number, value, start});
            continue;
        }

        switch (ch) {
        case '+':
            tokens.push_back({TokenType::Plus, 0.0, pos++});
            break;
        case '-':
            tokens.push_back({TokenType::Minus, 0.0, pos++});
            break;
        case '*':
            tokens.push_back({TokenType::Star, 0.0, pos++});
            break;
        case '/':
            tokens.push_back({TokenType::Slash, 0.0, pos++});
            break;
        case '^':
            tokens.push_back({TokenType::Caret, 0.0, pos++});
            break;
        case '(':
            tokens.push_back({TokenType::LParen, 0.0, pos++});
            break;
        case ')':
            tokens.push_back({TokenType::RParen, 0.0, pos++});
            break;
        default:
            throw CalcError(ErrorCode::UnknownCharacter,
                            std::string("unknown character '") + ch + "' at position " +
                                std::to_string(pos));
        }
    }

    tokens.push_back({TokenType::End, 0.0, size});
    return tokens;
}

}  // namespace calc
