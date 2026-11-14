#pragma once

#include <stdexcept>
#include <string>

namespace calc {

enum class ErrorCode {
    Syntax,
    DivisionByZero,
    Overflow,
    UnknownCharacter,
};

class CalcError : public std::runtime_error {
public:
    CalcError(ErrorCode code, const std::string& message);

    ErrorCode code() const noexcept { return code_; }

private:
    ErrorCode code_;
};

const char* errorCodeName(ErrorCode code) noexcept;

}  // namespace calc
