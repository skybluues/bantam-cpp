#include "Parser.h"

#include <cstdio>
#include <cstdlib>

#include "Parselet.h"

Parser::Parser(Iterator<Token>& tokens) : tokens_(tokens) {}

void Parser::registerParselet(TokenType type,
                              std::shared_ptr<PrefixParselet> parselet) {
    prefixParselets_[type] = parselet;
}

void Parser::registerParselet(TokenType type,
                              std::shared_ptr<InfixParselet> parselet) {
    infixParselets_[type] = parselet;
}

std::shared_ptr<Expression> Parser::parseExpression(int precedence) {
    Token token = nextToken();
    auto prefix = getPrefixParselet(token.type);
    auto left = prefix->parse(*this, token);
    while (precedence < getPrecedence()) {
        token = nextToken();
        auto infix = getInfixParselet(token.type);
        left = infix->parse(*this, left, token);
    }
    return left;
}

bool Parser::match(TokenType expected) {
    Token token = peek();
    if (token.type != expected) {
        return false;
    }
    nextToken();
    return true;
}

std::shared_ptr<PrefixParselet> Parser::getPrefixParselet(TokenType type) {
    auto it = prefixParselets_.find(type);
    if (it != prefixParselets_.end()) {
        return it->second;
    }
    fprintf(stderr, "No prefix parselet for token type\n");
    exit(1);
}

std::shared_ptr<InfixParselet> Parser::getInfixParselet(TokenType type) {
    auto it = infixParselets_.find(type);
    if (it != infixParselets_.end()) {
        return it->second;
    }
    fprintf(stderr, "No prefix parselet for token type\n");
    exit(1);
}

int Parser::getPrecedence() {
    Token token = peek();
    auto it = infixParselets_.find(token.type);
    if (it != infixParselets_.end()) {
        return it->second->getPrecedence();
    }
    return 0;
}

Token Parser::peek() {
    if (!cache_) {
        cache_ = tokens_.next();
    }
    return *cache_;
}

Token Parser::nextToken() {
    if (cache_) {
        Token temp = *cache_;
        cache_.reset();
        return temp;
    }
    return tokens_.next();
}

BantamParser::BantamParser(Iterator<Token>& tokens) : Parser(tokens) {
    registerParselet(TokenType::NAME, std::make_shared<NameParselet>());
    registerParselet(TokenType::ASSIGN, std::make_shared<AssignParselet>());
    registerParselet(TokenType::QUESTION,
                     std::make_shared<ConditionalParselet>());
    registerParselet(TokenType::LEFT_PAREN, std::make_shared<GroupParselet>());
    registerParselet(TokenType::LEFT_PAREN, std::make_shared<CallParselet>());

    registerParselet(TokenType::PLUS,
                     std::make_shared<PrefixOperatorParselet>(PREC_PREFIX));
    registerParselet(TokenType::MINUS,
                     std::make_shared<PrefixOperatorParselet>(PREC_PREFIX));
    registerParselet(TokenType::TILDE,
                     std::make_shared<PrefixOperatorParselet>(PREC_PREFIX));
    registerParselet(TokenType::BANG,
                     std::make_shared<PrefixOperatorParselet>(PREC_PREFIX));

    registerParselet(TokenType::BANG,
                     std::make_shared<PostfixOperatorParselet>(PREC_POSTFIX));

    registerParselet(TokenType::PLUS,
                     std::make_shared<BinaryOperatorParselet>(PREC_SUM, false));
    registerParselet(TokenType::MINUS,
                     std::make_shared<BinaryOperatorParselet>(PREC_SUM, false));
    registerParselet(
        TokenType::ASTERISK,
        std::make_shared<BinaryOperatorParselet>(PREC_PRODUCT, false));
    registerParselet(TokenType::SLASH, std::make_shared<BinaryOperatorParselet>(
                                           PREC_PRODUCT, false));
    registerParselet(TokenType::CARET, std::make_shared<BinaryOperatorParselet>(
                                           PREC_EXPONENT, true));
}
