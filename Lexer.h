#ifndef LEXER_H
#define LEXER_H

#include <string>

#include "Token.h"

template <typename T>
class Iterator {
public:
    virtual ~Iterator() = default;
    virtual bool hasNext() const = 0;
    virtual T next() = 0;
};

class Lexer : public Iterator<Token> {
public:
    Lexer(const std::string& input) : input_(input), position_(0) {}

    bool hasNext() const override { return true; }

    Token next() override {
        while (position_ < input_.size() && isspace(input_[position_])) {
            ++position_;
        }

        if (position_ >= input_.size()) {
            return {TokenType::END_OF_FILE, ""};
        }

        char currentChar = input_[position_];

        switch (currentChar) {
            case '(':
                ++position_;
                return {TokenType::LEFT_PAREN, "("};
            case ')':
                ++position_;
                return {TokenType::RIGHT_PAREN, ")"};
            case ',':
                ++position_;
                return {TokenType::COMMA, ","};
            case '=':
                ++position_;
                return {TokenType::ASSIGN, "="};
            case '+':
                ++position_;
                return {TokenType::PLUS, "+"};
            case '-':
                ++position_;
                return {TokenType::MINUS, "-"};
            case '*':
                ++position_;
                return {TokenType::ASTERISK, "*"};
            case '/':
                ++position_;
                return {TokenType::SLASH, "/"};
            case '^':
                ++position_;
                return {TokenType::CARET, "^"};
            case '~':
                ++position_;
                return {TokenType::TILDE, "~"};
            case '!':
                ++position_;
                return {TokenType::BANG, "!"};
            case '?':
                ++position_;
                return {TokenType::QUESTION, "?"};
            case ':':
                ++position_;
                return {TokenType::COLON, ":"};
            default:
                if (isalnum(currentChar)) {
                    size_t start = position_;
                    while (position_ < input_.size() &&
                           isalnum(input_[position_])) {
                        ++position_;
                    }
                    return {TokenType::NAME,
                            input_.substr(start, position_ - start)};
                } else {
                    fprintf(stderr, "Unknown character : %c\n", currentChar);
                    exit(1);  // Unknown character
                }
        }
    }

private:
    std::string input_;
    size_t position_;
};

#endif  // LEXER_H
