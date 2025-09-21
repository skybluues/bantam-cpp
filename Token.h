#ifndef TOKEN_H
#define TOKEN_H

#include <string>

enum class TokenType {
    LEFT_PAREN,
    RIGHT_PAREN,
    COMMA,
    ASSIGN,
    PLUS,
    MINUS,
    ASTERISK,
    SLASH,
    CARET,
    TILDE,
    BANG,
    QUESTION,
    COLON,
    NAME,
    END_OF_FILE,
};

struct Token {
    TokenType type;
    std::string text;
};

static char punctuator(TokenType type) {
    switch (type) {
        case TokenType::LEFT_PAREN:
            return '(';
        case TokenType::RIGHT_PAREN:
            return ')';
        case TokenType::COMMA:
            return ',';
        case TokenType::ASSIGN:
            return '=';
        case TokenType::PLUS:
            return '+';
        case TokenType::MINUS:
            return '-';
        case TokenType::ASTERISK:
            return '*';
        case TokenType::SLASH:
            return '/';
        case TokenType::CARET:
            return '^';
        case TokenType::TILDE:
            return '~';
        case TokenType::BANG:
            return '!';
        case TokenType::QUESTION:
            return '?';
        case TokenType::COLON:
            return ':';
        default:
            return '\0';  // Not a punctuator
    }
}

enum Precedence {
    PREC_NONE = 0,
    PREC_ASSIGNMENT = 1,   // =
    PREC_CONDITIONAL = 2,  // ?:
    PREC_SUM = 3,          // + -
    PREC_PRODUCT = 4,      // * /
    PREC_EXPONENT = 5,     // ^
    PREC_PREFIX = 6,       // -x !x ~x
    PREC_POSTFIX = 7,      // x++ x--
    PREC_CALL = 8          // myFunction(x)
};

#endif  // TOKEN_H
