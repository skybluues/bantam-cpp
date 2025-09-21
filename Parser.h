#ifndef PARSER_H
#define PARSER_H

#include <memory>
#include <optional>
#include <unordered_map>

#include "Expression.h"
#include "Lexer.h"
#include "Parselet.h"

class Parser {
public:
    Parser(Iterator<Token>& tokens);

    void registerParselet(TokenType type,
                          std::shared_ptr<PrefixParselet> parselet);
    void registerParselet(TokenType type,
                          std::shared_ptr<InfixParselet> parselet);
    std::shared_ptr<Expression> parseExpression(int precedence = 0);
    bool match(TokenType expected);

private:
    std::shared_ptr<PrefixParselet> getPrefixParselet(TokenType type);
    std::shared_ptr<InfixParselet> getInfixParselet(TokenType type);
    int getPrecedence();
    Token peek();
    Token nextToken();

    Iterator<Token>& tokens_;
    std::optional<Token> cache_;
    std::unordered_map<TokenType, std::shared_ptr<PrefixParselet>>
        prefixParselets_;
    std::unordered_map<TokenType, std::shared_ptr<InfixParselet>>
        infixParselets_;
};

class BantamParser : public Parser {
public:
    BantamParser(Iterator<Token>& tokens);
};

#endif  // PARSER_H
