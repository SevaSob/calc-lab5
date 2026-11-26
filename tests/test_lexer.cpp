#include <cmath>
#include <iostream>
#include <string>
#include <vector>

#include "calc/error.h"
#include "calc/lexer.h"
#include "calc/token.h"

namespace {

int failures = 0;

void expectTypes(const std::string& input, const std::vector<calc::TokenType>& expected) {
    try {
        const calc::Lexer lexer(input);
        const auto tokens = lexer.tokenize();
        bool ok = tokens.size() == expected.size();
        if (ok) {
            for (std::size_t i = 0; i < expected.size(); ++i) {
                if (tokens[i].type != expected[i]) {
                    ok = false;
                    break;
                }
            }
        }
        if (!ok) {
            std::cerr << "FAIL: token types for \"" << input << "\"\n";
            ++failures;
        }
    } catch (const std::exception& error) {
        std::cerr << "FAIL: \"" << input << "\" threw: " << error.what() << '\n';
        ++failures;
    }
}

void expectNumbers(const std::string& input, const std::vector<double>& expected) {
    try {
        const calc::Lexer lexer(input);
        const auto tokens = lexer.tokenize();
        std::vector<double> actual;
        for (const auto& token : tokens) {
            if (token.type == calc::TokenType::Number) {
                actual.push_back(token.number);
            }
        }
        bool ok = actual.size() == expected.size();
        if (ok) {
            for (std::size_t i = 0; i < expected.size(); ++i) {
                if (std::abs(actual[i] - expected[i]) > 1e-12) {
                    ok = false;
                    break;
                }
            }
        }
        if (!ok) {
            std::cerr << "FAIL: numbers for \"" << input << "\"\n";
            ++failures;
        }
    } catch (const std::exception& error) {
        std::cerr << "FAIL: \"" << input << "\" threw: " << error.what() << '\n';
        ++failures;
    }
}

void expectError(const std::string& input, calc::ErrorCode expected) {
    try {
        const calc::Lexer lexer(input);
        lexer.tokenize();
        std::cerr << "FAIL: \"" << input << "\" did not throw\n";
        ++failures;
    } catch (const calc::CalcError& error) {
        if (error.code() != expected) {
            std::cerr << "FAIL: \"" << input << "\" error " << calc::errorCodeName(error.code())
                      << ", expected " << calc::errorCodeName(expected) << '\n';
            ++failures;
        }
    }
}

}  // namespace

int main() {
    using calc::TokenType;

    expectTypes("1 + 2", {TokenType::Number, TokenType::Plus, TokenType::Number, TokenType::End});
    expectTypes("(1.5*-2)/3",
                {TokenType::LParen, TokenType::Number, TokenType::Star, TokenType::Minus,
                 TokenType::Number, TokenType::RParen, TokenType::Slash, TokenType::Number,
                 TokenType::End});
    expectTypes("", {TokenType::End});
    expectTypes("   ", {TokenType::End});
    expectTypes("2^3", {TokenType::Number, TokenType::Caret, TokenType::Number,
                 TokenType::End});

    expectNumbers("12 .5 1. 3.25", {12.0, 0.5, 1.0, 3.25});

    expectError("1 @ 2", calc::ErrorCode::UnknownCharacter);
    expectError("1.2.3", calc::ErrorCode::Syntax);
    expectError(".", calc::ErrorCode::Syntax);

    if (failures != 0) {
        std::cerr << failures << " test(s) failed\n";
        return 1;
    }
    std::cout << "lexer tests passed\n";
    return 0;
}
