#include "calc/help.h"

namespace calc {

void printHelp(std::ostream& out) {
    out << "calc 1.0 - console calculator\n"
           "\n"
           "Usage:\n"
           "  calc.exe                  interactive mode\n"
           "  calc.exe \"EXPRESSION\"     evaluate an expression\n"
           "  calc.exe --help           show this help\n"
           "\n"
           "Operators:\n"
           "  +  -  *  /  ^             ^ is right-associative\n"
           "  ( )                       grouping\n"
           "  unary + and -\n"
           "\n"
           "Examples:\n"
           "  calc.exe \"2 + 3 * 4\"       14\n"
           "  calc.exe \"(1 + 2) ^ 3\"     27\n"
           "  calc.exe \"2^3^2\"           512\n"
           "\n"
           "Interactive mode: type 'help' for this text, 'quit' to exit.\n";
}

}  // namespace calc
