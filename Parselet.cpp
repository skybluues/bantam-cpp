#include "Parselet.h"

#include <cstdio>
#include <cstdlib>
#include <memory>
#include <vector>

#include "Expression.h"
#include "Parser.h"

// AssignParselet
std::shared_ptr<Expression> AssignParselet::parse(
    Parser& parser, std::shared_ptr<Expression> left, Token op) {
    auto nameExpr = std::dynamic_pointer_cast<NameExpression>(left);
    if (!nameExpr) {
        fprintf(stderr, "Invalid assignment target\n");
        exit(1);
    }
    auto right = parser.parseExpression(PREC_ASSIGNMENT - 1);
    return std::make_shared<AssignExpression>(nameExpr->getName(), right);
}
int AssignParselet::getPrecedence() const { return PREC_ASSIGNMENT; }

// BinaryOperatorParselet
BinaryOperatorParselet::BinaryOperatorParselet(int precedence, bool isRight)
    : precedence_(precedence), isRight_(isRight) {}
std::shared_ptr<Expression> BinaryOperatorParselet::parse(
    Parser& parser, std::shared_ptr<Expression> left, Token op) {
    auto right = parser.parseExpression(precedence_ - (isRight_ ? 1 : 0));
    return std::make_shared<OperatorExpression>(op.type, left, right);
}
int BinaryOperatorParselet::getPrecedence() const { return precedence_; }

// CallParselet
std::shared_ptr<Expression> CallParselet::parse(
    Parser& parser, std::shared_ptr<Expression> left, Token op) {
    std::vector<std::shared_ptr<Expression>> args;
    if (!parser.match(TokenType::RIGHT_PAREN)) {
        do {
            args.push_back(parser.parseExpression());
        } while (parser.match(TokenType::COMMA));
        if (!parser.match(TokenType::RIGHT_PAREN)) {
            fprintf(stderr, "Expected ')' after function arguments\n");
            exit(1);
        }
    }
    return std::make_shared<CallExpression>(left, args);
}
int CallParselet::getPrecedence() const { return PREC_CALL; }

// ConditionalParselet
std::shared_ptr<Expression> ConditionalParselet::parse(
    Parser& parser, std::shared_ptr<Expression> left, Token op) {
    auto thenBranch = parser.parseExpression();
    if (!parser.match(TokenType::COLON)) {
        fprintf(stderr, "Expected ':' in conditional expression\n");
        exit(1);
    }
    auto elseBranch = parser.parseExpression(PREC_CONDITIONAL - 1);
    return std::make_shared<ConditionalExpression>(left, thenBranch,
                                                   elseBranch);
}
int ConditionalParselet::getPrecedence() const { return PREC_CONDITIONAL; }

// GroupParselet
std::shared_ptr<Expression> GroupParselet::parse(Parser& parser, Token op) {
    auto expr = parser.parseExpression();
    if (!parser.match(TokenType::RIGHT_PAREN)) {
        fprintf(stderr, "Expected ')' after expression\n");
        exit(1);
    }
    return expr;
}
int GroupParselet::getPrecedence() const { return PREC_NONE; }

// NameParselet
std::shared_ptr<Expression> NameParselet::parse(Parser& parser, Token op) {
    return std::make_shared<NameExpression>(op.text);
}
int NameParselet::getPrecedence() const { return PREC_NONE; }

// PrefixOperatorParselet
PrefixOperatorParselet::PrefixOperatorParselet(int precedence)
    : precedence_(precedence) {}
std::shared_ptr<Expression> PrefixOperatorParselet::parse(Parser& parser,
                                                          Token op) {
    auto right = parser.parseExpression(precedence_ - 1);
    return std::make_shared<PrefixExpression>(op.type, right);
}
int PrefixOperatorParselet::getPrecedence() const { return precedence_; }

// PostfixOperatorParselet
PostfixOperatorParselet::PostfixOperatorParselet(int precedence)
    : precedence_(precedence) {}
std::shared_ptr<Expression> PostfixOperatorParselet::parse(
    Parser& parser, std::shared_ptr<Expression> left, Token op) {
    return std::make_shared<PostfixExpression>(left, op.type);
}
int PostfixOperatorParselet::getPrecedence() const { return precedence_; }
