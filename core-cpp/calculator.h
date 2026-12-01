#ifndef MULTICALC_CALCULATOR_H
#define MULTICALC_CALCULATOR_H

#include <string_view>

namespace multicalc {

// Evaluates an arithmetic expression string and returns the result.
//
// Parses the expression into a post-order expression tree, then evaluates it
// in a single forward pass. Throws std::runtime_error on invalid input,
// division by zero, or non-finite results.
double calculate(std::string_view expression);

}  // namespace multicalc

#endif
