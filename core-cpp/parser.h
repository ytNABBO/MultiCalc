#ifndef MULTICALC_PARSER_H
#define MULTICALC_PARSER_H

#include "expression.h"

#include <string_view>

namespace multicalc {

// Parses an arithmetic expression string into a post-order expression tree.
//
// Grammar (recursive descent, precedence climbing):
//   sum    := product (('+' | '-') product)*
//   product:= factor (('*' | '/') factor)*
//   factor := '-' factor | '(' sum ')' | number
//
// Numbers support decimals (2.5, .75) and scientific notation (1.25e2).
// Nesting is limited to 128 levels to prevent stack overflow.
ExpressionTree parseExpression(std::string_view expression);

}  // namespace multicalc

#endif
