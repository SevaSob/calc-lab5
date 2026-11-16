#pragma once

#include <string_view>
#include <vector>

#include "calc/token.h"

namespace calc {

class Lexer {
public:
    explicit Lexer(std::string_view input);

    std::vector<Token> tokenize() const;

private:
    std::string_view input_;
};

}  // namespace calc
