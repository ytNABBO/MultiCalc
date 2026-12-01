#ifndef MULTICALC_EXPRESSION_H
#define MULTICALC_EXPRESSION_H

#include <cstddef>
#include <variant>
#include <vector>

namespace multicalc {

using NodeIndex = std::size_t;

// Unary minus node: negates the value of its single operand.
struct UnaryMinus {
    NodeIndex operand;
};

// Binary expression node: applies `operation` (+, -, *, /) to left and right.
struct BinaryExpression {
    char operation;
    NodeIndex left;
    NodeIndex right;
};

// A node in the expression tree is either a literal number, a unary minus,
// or a binary operation.
using Node = std::variant<double, UnaryMinus, BinaryExpression>;

// Children precede their parents in the vector (post-order), so a single
// forward pass evaluates every node before its parent. The last node is
// the root of the tree.
using ExpressionTree = std::vector<Node>;

}  // namespace multicalc

#endif
