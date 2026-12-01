#include "parser.h"

#include <cctype>
#include <charconv>
#include <cmath>
#include <stdexcept>
#include <string>
#include <system_error>
#include <utility>

namespace multicalc {
namespace {

// The Parser turns a raw expression string (like "2 + 3 * (4 - 1)") into an
// expression tree. It uses "recursive descent" parsing: each grammar rule
// becomes a function that calls the others.
//
// Grammar (operator precedence, highest first):
//   sum    := product (('+' | '-') product)*   // addition and subtraction
//   product:= factor (('*' | '/') factor)*     // multiplication and division
//   factor := '-' factor | '(' sum ')' | number // negation, parentheses, numbers
//
// Numbers support decimals (2.5, .75) and scientific notation (1.25e2).
// Nesting is limited to 128 levels to prevent a stack overflow.
class Parser {
public:
    explicit Parser(std::string_view expression) : expression_(expression) {}

    // Parse the whole expression and return the resulting tree.
    ExpressionTree parse() {
        parseSum(0); // Start at the lowest-precedence rule (addition/subtraction).
        skipWhitespace();
        if (position_ != expression_.size()) {
            fail("Unexpected character"); // Leftover text means the input is invalid.
        }
        return std::move(nodes_);
    }

private:
    static constexpr std::size_t maxNesting = 128;

    // Parse a sum: a product, then zero or more (+ product) or (- product).
    // Returns the index of the root node for this sub-expression.
    NodeIndex parseSum(std::size_t depth) {
        NodeIndex left = parseProduct(depth);
        while (const char operation = takeToken("+-")) {
            const NodeIndex right = parseProduct(depth);
            left = append(BinaryExpression{operation, left, right});
        }
        return left;
    }

    // Parse a product: a factor, then zero or more (* factor) or (/ factor).
    NodeIndex parseProduct(std::size_t depth) {
        NodeIndex left = parseFactor(depth);
        while (const char operation = takeToken("*/")) {
            const NodeIndex right = parseFactor(depth);
            left = append(BinaryExpression{operation, left, right});
        }
        return left;
    }

    // Parse a factor: negation, a parenthesized sum, or a plain number.
    NodeIndex parseFactor(std::size_t depth) {
        if (depth > maxNesting) {
            skipWhitespace();
            fail("Expression is nested too deeply");
        }

        switch (takeToken("-(")) {
        case '-':
            // Unary minus: negate whatever comes next.
            return append(UnaryMinus{parseFactor(depth + 1)});
        case '(': {
            // Parenthesized sub-expression: parse inside, then expect ')'.
            const NodeIndex inner = parseSum(depth + 1);
            if (!takeToken(")")) {
                fail("Expected ')'");
            }
            return inner;
        }
        default:
            return parseNumber();
        }
    }

    // Parse a number: digits, optional decimal point, optional exponent.
    NodeIndex parseNumber() {
        if (position_ == expression_.size()) {
            fail("Expected a number or '('");
        }

        const char* first = expression_.data() + position_;
        const char* last = expression_.data() + expression_.size();
        double value = 0;
        // std::from_chars turns the text into a double. end points past the
        // last character it consumed; error tells us if it failed.
        const auto [end, error] = std::from_chars(first, last, value);

        if (error == std::errc::invalid_argument) {
            fail("Expected a number or '('");
        }
        if (error == std::errc::result_out_of_range || !std::isfinite(value)) {
            fail("Number is out of range");
        }

        position_ += static_cast<std::size_t>(end - first);
        return append(value);
    }

    // If the current character is one of the given tokens, consume it and
    // return it. Otherwise return '\0' (nothing matched).
    char takeToken(std::string_view tokens) {
        skipWhitespace();
        if (position_ == expression_.size() ||
            tokens.find(expression_[position_]) == std::string_view::npos) {
            return '\0';
        }
        return expression_[position_++];
    }

    // Skip over spaces and tabs so they don't break parsing.
    void skipWhitespace() {
        while (position_ < expression_.size() &&
               std::isspace(static_cast<unsigned char>(expression_[position_]))) {
            ++position_;
        }
    }

    // Add a node to the tree and return its index (its address in the vector).
    NodeIndex append(Node node) {
        nodes_.push_back(node);
        return nodes_.size() - 1;
    }

    // Throw an error that includes where in the expression it happened.
    [[noreturn]] void fail(std::string_view message) const {
        throw std::runtime_error(std::string(message) + " at position " +
                                 std::to_string(position_ + 1));
    }

    std::string_view expression_; // The text we're parsing (no copy made).
    std::size_t position_ = 0;    // How far we've read into expression_.
    ExpressionTree nodes_;        // The tree we're building, one node at a time.
};

}  // namespace

// Public entry point: create a parser and run it.
ExpressionTree parseExpression(std::string_view expression) {
    return Parser{expression}.parse();
}

}  // namespace multicalc
