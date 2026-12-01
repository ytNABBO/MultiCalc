#include "calculator.h"

#include <charconv>
#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <string_view>
#include <system_error>

namespace {

// CLI expressions are capped at 4,091 bytes (the TCP server allows 4,096
// bytes total including the "CALC " prefix and line ending).
constexpr std::size_t maxExpressionBytes = 4091;

// Print a finite double using the shortest round-trip representation. This
// preserves formatting such as signed zero (-0) and scientific notation
// exactly as the engine computed it.
//
// std::to_chars writes the number into a character buffer. end points past
// the last character written; error tells us if it failed.
void printResult(double value) {
    char output[64];
    const auto [end, error] = std::to_chars(output, output + sizeof output, value);
    if (error != std::errc{}) {
        throw std::runtime_error("Could not format the result");
    }
    std::cout.write(output, end - output) << '\n';
}

}  // namespace

// Entry point for the standalone calculator CLI.
//
// Usage: calc "<expression>"
//
// Exit codes:
//   0 - calculation succeeded, result printed to stdout
//   1 - invalid expression or arithmetic error
//   2 - incorrect usage (wrong argument count)
int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: calc \"<expression>\"\n";
        return 2;
    }

    // std::string_view is a lightweight "view" of the text in argv[1];
    // it doesn't copy the string.
    const std::string_view expression(argv[1]);
    if (expression.size() > maxExpressionBytes) {
        std::cerr << "Error: Expression exceeds " << maxExpressionBytes << " bytes\n";
        return 1;
    }

    try {
        printResult(multicalc::calculate(expression));
    } catch (const std::runtime_error& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }
}
