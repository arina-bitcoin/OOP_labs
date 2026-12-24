// Задача: сделать дерево выражений (арифметическое выражение)
// Базовый абстрактный класс Node и от него наследуется Number число и операнды архифметические 
// (плюс, минус, деление и умножение). Надо смотреть чтобы при делении если делим на 0 то исключение было. 
// В маин показать пример и пример где деление на 0 дает исключение и надо его словить



#include <iostream>
#include <memory>
#include <stdexcept>
#include <utility>

class Node {
public:
    virtual ~Node() = default;
    virtual double evaluate() const = 0;
};

class Number final : Node {
    double value_;
public:
    explicit Number(double value): value_(value) {}
    double evaluate() const override {
        return value_;
    }

};

class BinaryOperation : public Node {
    std::unique_ptr<Node> left_;
    std::unique_ptr<Node> right_;
protected:
    const Node& left() const noexcept {
        return *left_;
    }

    const Node& right() const noexcept {
        return *right_;
    }
public:
    BinaryOperation(std::unique_ptr<Node> left,
                    std::unique_ptr<Node> right)
        : left_(std::move(left)), right_(std::move(right)) {
        if (!left_ || !right_) {
            throw std::invalid_argument(
                "У бинарной операции должно быть два операнда");
        }
    }
};

class Add final : public BinaryOperation {
    using BinaryOperation::BinaryOperation;
    double evaluate() const override {
        return left().evaluate() + right().evaluate();
    }
};

class Subtract final : public BinaryOperation {
public:
    using BinaryOperation::BinaryOperation;

    double evaluate() const override {
        return left().evaluate() - right().evaluate();
    }
};

class Multiply final : public BinaryOperation {
public:
    using BinaryOperation::BinaryOperation;

    double evaluate() const override {
        return left().evaluate() * right().evaluate();
    }
};

class Divide final : public BinaryOperation {
public:
    using BinaryOperation::BinaryOperation;

    double evaluate() const override {
        const double divisor = right().evaluate();
        static constexpr double eps = 1e-12;
        if (!std::isfinite(divisor) || std::fabs(divisor) <= eps) {
            throw std::invalid_argument(
                "Деление на ноль в дереве выражения");
        }
        return left().evaluate() / divisor;
    }
};


int main() {
    // ((2 + 3) * (4 - 1)) / 5 = 3

    auto sum = std::make_unique<Add>(
        std::make_unique<Number>(2.0),
        std::make_unique<Number>(3.0));

    auto difference = std::make_unique<Subtract>(
        std::make_unique<Number>(4.0),
        std::make_unique<Number>(1.0));

    auto product = std::make_unique<Multiply>(
        std::move(sum),
        std::move(difference));

    auto expression = std::make_unique<Divide>(
        std::move(product),
        std::make_unique<Number>(5.0));

    const Node& root = *expression;
    std::cout << "Значение выражения: "
              << root.evaluate() << '\n';

    auto invalid_expression = std::make_unique<Divide>(
        std::make_unique<Number>(10.0),
        std::make_unique<Number>(0.0));

    try {
        std::cout << invalid_expression->evaluate() << '\n';
    } catch (const std::invalid_argument& error) {
        std::cerr << "Ошибка вычисления: " << error.what() << '\n';
    }
}