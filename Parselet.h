#ifndef PARSELET_H
#define PARSELET_H

#include <memory>

#include "Expression.h"
#include "Token.h"

class Parser;

class PrefixParselet {
public:
    virtual ~PrefixParselet() = default;
    virtual std::shared_ptr<Expression> parse(Parser& parser, Token op) = 0;
    virtual int getPrecedence() const = 0;
};

class InfixParselet {
public:
    virtual ~InfixParselet() = default;
    virtual std::shared_ptr<Expression> parse(Parser& parser,
                                              std::shared_ptr<Expression> left,
                                              Token op) = 0;
    virtual int getPrecedence() const = 0;
};

class AssignParselet : public InfixParselet {
public:
    std::shared_ptr<Expression> parse(Parser& parser,
                                      std::shared_ptr<Expression> left,
                                      Token op) override;
    int getPrecedence() const override;
};

class BinaryOperatorParselet : public InfixParselet {
public:
    BinaryOperatorParselet(int precedence, bool isRight);
    std::shared_ptr<Expression> parse(Parser& parser,
                                      std::shared_ptr<Expression> left,
                                      Token op) override;
    int getPrecedence() const override;

private:
    int precedence_;
    bool isRight_;
};

class CallParselet : public InfixParselet {
public:
    std::shared_ptr<Expression> parse(Parser& parser,
                                      std::shared_ptr<Expression> left,
                                      Token op) override;
    int getPrecedence() const override;
};

class ConditionalParselet : public InfixParselet {
public:
    std::shared_ptr<Expression> parse(Parser& parser,
                                      std::shared_ptr<Expression> left,
                                      Token op) override;
    int getPrecedence() const override;
};

class GroupParselet : public PrefixParselet {
public:
    std::shared_ptr<Expression> parse(Parser& parser, Token op) override;
    int getPrecedence() const override;
};

class NameParselet : public PrefixParselet {
public:
    std::shared_ptr<Expression> parse(Parser& parser, Token op) override;
    int getPrecedence() const override;
};

class PrefixOperatorParselet : public PrefixParselet {
public:
    PrefixOperatorParselet(int precedence);
    std::shared_ptr<Expression> parse(Parser& parser, Token op) override;
    int getPrecedence() const override;

private:
    int precedence_;
};

class PostfixOperatorParselet : public InfixParselet {
public:
    PostfixOperatorParselet(int precedence);
    std::shared_ptr<Expression> parse(Parser& parser,
                                      std::shared_ptr<Expression> left,
                                      Token op) override;
    int getPrecedence() const override;

private:
    int precedence_;
};

#endif  // PARSELET_H
