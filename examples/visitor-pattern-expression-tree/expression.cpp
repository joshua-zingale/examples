#include<iostream>
#include<memory>
#include<utility>
#include<typeindex>
#include<unordered_map>


class Lit;
class Add;
class Mul;

class IExpressionVisitor {
    public:
    virtual void visit(Lit const &l) = 0;
    virtual void visit(Add const &a) = 0;
    virtual void visit(Mul const &a) = 0;
};


class Expression {
    public:
    virtual ~Expression() = default;
    virtual void accept(IExpressionVisitor &visitor) const = 0;
};

class Lit : public Expression {

    private:
    double value;

    public:
    Lit(double value) : value(value) {}

    void accept(IExpressionVisitor &visitor) const override { visitor.visit(*this); }

    double getValue() const { return value; }
    
};

class Add : public Expression {
    private:
    std::unique_ptr<Expression> left;
    std::unique_ptr<Expression> right;

    public:

    Add(std::unique_ptr<Expression> left, std::unique_ptr<Expression> right) : left(std::move(left)), right(std::move(right)) {}
    void accept(IExpressionVisitor &visitor) const override { visitor.visit(*this); }

    const Expression& getLeft() const {
        return *left;
    }
    const Expression& getRight() const {
        return *right;
    }


};

class Mul : public Expression {
    private:
    std::unique_ptr<Expression> left;
    std::unique_ptr<Expression> right;

    public:

    Mul(std::unique_ptr<Expression> left, std::unique_ptr<Expression> right) : left(std::move(left)), right(std::move(right)) {}
    void accept(IExpressionVisitor &visitor) const override { visitor.visit(*this); }

    const Expression& getLeft() const {
        return *left;
    }
    const Expression& getRight() const {
        return *right;
    }


};


class EvaluationVisitor : public IExpressionVisitor {
    private:
    double value;

    public:
    double getValue() const { return value; }

    void visit(Lit const &l) override {
        this->value = l.getValue();
    }
    void visit(Add const &a) override {
        a.getLeft().accept(*this);
        auto lvalue = this->value;

        a.getRight().accept(*this);
        auto rvalue = this->value;

        this->value = lvalue + rvalue;
    }
    void visit(Mul const &a) override {
        a.getLeft().accept(*this);
        auto lvalue = this->value;

        a.getRight().accept(*this);
        auto rvalue = this->value;

        this->value = lvalue * rvalue;
    }
};

class PrinterVisitor : public IExpressionVisitor {
    private:
    std::unordered_map<std::type_index, int> precedenceTable = {
        {typeid(Lit), 100},
        {typeid(Mul), 50},
        {typeid(Add), 1},
    };

    int getPrecedense(Expression const &e) {
        return precedenceTable.at(std::type_index(typeid(e)));
    }

    void printWithParenthesesAsNeeded(Expression const &current, Expression const &sub) {
        bool parenthesize = getPrecedense(current) > getPrecedense(sub);
        if (parenthesize) std::cout << "(";
        sub.accept(*this);
        if (parenthesize) std::cout << ")";
    }

    public:

    void visit(Lit const &l) override {
        std::cout << l.getValue();
    }
    void visit(Add const &a) override {
        printWithParenthesesAsNeeded(a, a.getLeft());
        std::cout << " + ";
        printWithParenthesesAsNeeded(a, a.getRight());
    }

    void visit(Mul const &a) override {
        printWithParenthesesAsNeeded(a, a.getLeft());
        std::cout << " * ";
        printWithParenthesesAsNeeded(a, a.getRight());
    }
};

std::unique_ptr<Expression> lit(double v) {
    return std::make_unique<Lit>(v);
}

int main() {
    auto tree = Add(std::make_unique<Mul>(lit(3), lit(2)), std::make_unique<Mul>(lit(3), std::make_unique<Add>(lit(3), lit(4))));
    EvaluationVisitor ev; 
    PrinterVisitor pv; 
    tree.accept(ev);

    tree.accept(pv);
    std::cout << " = " << ev.getValue() << std::endl;
}