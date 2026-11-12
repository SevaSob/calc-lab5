#pragma once

#include <string_view>

namespace calc {

class Calculator {
public:
    double evaluate(std::string_view expression) const;
};

}  // namespace calc
