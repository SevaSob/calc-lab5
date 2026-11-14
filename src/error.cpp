#include "calc/error.h"

namespace calc {

CalcError::CalcError(ErrorCode code, const std::string& message)
    : std::runtime_error(message), code_(code) {}

const char* errorCodeName(ErrorCode code) noexcept {
    switch (code) {
    case ErrorCode::Syntax:
        return "SYNTAX";
    case ErrorCode::DivisionByZero:
        return "DIVISION_BY_ZERO";
    case ErrorCode::Overflow:
        return "OVERFLOW";
    case ErrorCode::UnknownCharacter:
        return "UNKNOWN_CHARACTER";
    }
    return "UNKNOWN";
}

}  // namespace calc
