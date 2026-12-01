#ifndef MULTICALC_EXPRESSION_H
#define MULTICALC_EXPRESSION_H

#include <cstddef>
#include <variant>
#include <vector>

namespace multicalc {

using NodeIndex = std::size_t;

// A "unary minus" node: negates the value of its single operand.
// For example, in "-5", this wraps the number 5.
struct UnaryMinus {
    NodeIndex operand;
};

// A binary expression node: applies one operation (+, -, *, /) to a left
// and right operand. For example, in "2 + 3", operation is '+'.
struct BinaryExpression {
    char operation;
    NodeIndex left;
    NodeIndex right;
};

// A node in the expression tree is one of three things:
//   - a plain number (double)
//   - a unary minus (UnaryMinus)
//   - a binary operation (BinaryExpression)
//
// std::variant is like a box that can hold exactly one of these types at a time.
using Node = std::variant<double, UnaryMinus, BinaryExpression>;

// The whole expression tree is stored as a flat vector of nodes.
// Children always appear before their parents (post-order), so evaluating
// is just one forward pass: by the time you reach a node, its operands
// are already computed. The last node is the root (final answer).
using ExpressionTree = std::vector<Node>;

}  // namespace multicalc

#endif
