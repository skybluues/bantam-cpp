#ifndef EXPRESSION_H
#define EXPRESSION_H

#include <memory>
#include <sstream>
#include <vector>

#include "Token.h"

class Expression {
public:
    virtual ~Expression() = default;
    virtual void print(std::stringstream& ss) const = 0;
};

class AssignExpression : public Expression {
public:
    AssignExpression(const std::string& name, std::shared_ptr<Expression> value)
        : name_(name), value_(value) {}
    void print(std::stringstream& ss) const override {
        ss << "(" << name_ << " = ";
        value_->print(ss);
        ss << ")";
    }

private:
    std::string name_;
    std::shared_ptr<Expression> value_;
};

class CallExpression : public Expression {
public:
    CallExpression(std::shared_ptr<Expression> callee,
                   const std::vector<std::shared_ptr<Expression>>& args)
        : callee_(callee), args_(args) {}
    void print(std::stringstream& ss) const override {
        callee_->print(ss);
        ss << "(";
        for (size_t i = 0; i < args_.size(); ++i) {
            args_[i]->print(ss);
            if (i < args_.size() - 1) {
                ss << ", ";
            }
        }
        ss << ")";
    }

private:
    std::shared_ptr<Expression> callee_;
    std::vector<std::shared_ptr<Expression>> args_;
};

class ConditionalExpression : public Expression {
public:
    ConditionalExpression(std::shared_ptr<Expression> condition,
                          std::shared_ptr<Expression> thenBranch,
                          std::shared_ptr<Expression> elseBranch)
        : condition_(condition),
          thenBranch_(thenBranch),
          elseBranch_(elseBranch) {}
    void print(std::stringstream& ss) const override {
        ss << "(";
        condition_->print(ss);
        ss << " ? ";
        thenBranch_->print(ss);
        ss << " : ";
        elseBranch_->print(ss);
        ss << ")";
    }

private:
    std::shared_ptr<Expression> condition_;
    std::shared_ptr<Expression> thenBranch_;
    std::shared_ptr<Expression> elseBranch_;
};

class NameExpression : public Expression {
public:
    NameExpression(const std::string& name) : name_(name) {}
    void print(std::stringstream& ss) const override { ss << name_; }
    std::string getName() const { return name_; }

private:
    std::string name_;
};

class OperatorExpression : public Expression {
public:
    OperatorExpression(TokenType op, std::shared_ptr<Expression> left,
                       std::shared_ptr<Expression> right)
        : op_(op), left_(left), right_(right) {}
    void print(std::stringstream& ss) const override {
        ss << "(";
        left_->print(ss);
        ss << " " << punctuator(op_) << " ";
        right_->print(ss);
        ss << ")";
    }

private:
    TokenType op_;
    std::shared_ptr<Expression> left_;
    std::shared_ptr<Expression> right_;
};

class PostfixExpression : public Expression {
public:
    PostfixExpression(std::shared_ptr<Expression> left, TokenType op)
        : left_(left), op_(op) {}
    void print(std::stringstream& ss) const override {
        ss << "(";
        left_->print(ss);
        ss << punctuator(op_) << ")";
    }

private:
    std::shared_ptr<Expression> left_;
    TokenType op_;
};

class PrefixExpression : public Expression {
public:
    PrefixExpression(TokenType op, std::shared_ptr<Expression> right)
        : op_(op), right_(right) {}
    void print(std::stringstream& ss) const override {
        ss << "(" << punctuator(op_);
        right_->print(ss);
        ss << ")";
    }

private:
    TokenType op_;
    std::shared_ptr<Expression> right_;
};

#endif  // EXPRESSION_H
