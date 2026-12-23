// 7. Иерархия геометрических фигур

// Сложность: средняя–высокая.
// Создайте абстрактный Shape и классы Circle, Rectangle, Triangle.
// Требования

// В Shape объявить виртуальный деструктор и чисто виртуальные:
// area();
// perimeter();
// clone();
// print().
// В производных классах использовать override; листовые классы пометить final.
// Конструкторы проверяют положительность размеров и существование треугольника.
// Фабрика make_shape(description) возвращает std::unique_ptr<Shape>.
// Набор фигур хранится как std::vector<std::unique_ptr<Shape>>.
// Вычислить суммарную площадь и отсортировать фигуры по площади.
// Реализовать operator<< через виртуальный print, без ручного перебора типов.
// Отдельно продемонстрировать typeid и dynamic_cast, объяснив, почему они не нужны для обычного расчёта площади.
// Через clone() создать независимую копию набора.
// Дополнительная мини-задача

// Постройте иерархию Person → Student, Employee → WorkingStudent. Используйте виртуальное наследование Person, покажите порядок конструирования и объясните, почему виртуальную базу инициализирует WorkingStudent.


#include <algorithm>
#include <cassert>
#include <cmath>
#include <iostream>
#include <memory>
#include <numbers>
#include <sstream>
#include <stdexcept>
#include <string>
#include <typeinfo>
#include <vector>



class Shape {
public:
    virtual double area() const = 0;
    virtual double perimeter() const = 0;
    virtual std::unique_ptr<Shape> clone() const = 0;
    virtual void print(std::ostream& os) const = 0;
    virtual ~Shape() = default;
    friend std::ostream& operator<<(std::ostream& os, const Shape& shape) {
        shape.print(os);
        return os;
    }
};

class Circle final : public Shape {
    double radius_;
public:
    explicit Circle(double radius = 0) {
        if (radius < 0) {
            throw std::invalid_argument("MUST NOT BE NEGATIVE");
        }
        radius_ = radius;
    }

    double radius() const noexcept { return radius_; }

    double area() const noexcept override  { return  std::numbers::pi * radius_ * radius_; }
    double perimeter() const noexcept override  {return 2 *  std::numbers::pi * radius_; }
    std::unique_ptr<Shape> clone() const override {
        return std::make_unique<Circle>(*this);
    }
    void print(std::ostream& os) const override {
        os << "Circle: radius=" << radius_ << ", area=" << area() << ", P=" << perimeter() <<'\n';
    }
};

class Rectangle final : public Shape {
    double width_;
    double height_;
public:
    Rectangle(double width, double height) {
        if (width < 0 || height < 0) {
            throw std::invalid_argument("MUST NOT BE NEGATIVE");
        }
        width_ = width; height_ = height;
    }

    double width() const noexcept {return width_;}
    double height() const noexcept {return height_;}

    double area() const noexcept override {
        return width_ * height_;
    }
    double perimeter() const noexcept override {
        return 2.0 * (width_ + height_);
    }

    std::unique_ptr<Shape> clone() const override {
        return std::make_unique<Rectangle>(*this);
    }

    void print(std::ostream& os) const override {
        os << "Rectangle: width=" << width_ << ", height=" << height_ << ", area=" << area() << ", P=" << perimeter() <<'\n';
    }
};


class Triangle final : public Shape {
    double a_;
    double b_;
    double c_;
public:
    Triangle(double a, double b, double c) {
        if (a < 0 || b < 0 || c < 0){
            throw std::invalid_argument("MUST NOT BE NEGATIVE");
        }
        if (a + b <= c || b + c <= a || a + c <= b) {
            throw std::invalid_argument("NOT A TRIANGLE");
        }
        a_ = a; b_= b; c_ = c;
    }

    double area() const override {
        double pp = perimeter() / 2;
        double res = std::sqrt(pp * (pp - a_) * (pp - b_) * (pp - c_));
        return res;
    }
    double perimeter() const override {return a_ + b_ + c_; }
    std::unique_ptr<Shape> clone() const override {
        return std::make_unique<Triangle>(*this);
    }
    void print(std::ostream& os) const override {
        os << "Triangle: a=" << a_ << ", b=" << b_ << ", c=" << c_ <<", area=" << area() << ", P=" << perimeter() <<'\n';
    }
};

std::unique_ptr<Shape> make_shape(const std::string& description) {
    std::istringstream iss(description);
    std::string kind;
    if (!(iss >> kind)) {
        throw std::invalid_argument("Empty shape description");
    }

    auto ensure_end = [&iss]() {
        std::string extra;
        if (iss >> extra) {
            throw std::invalid_argument("Unexpected extra tokens: " + extra);
        }
    };

    if (kind == "circle") {
        double r = 0.0;
        if (!(iss >> r)) {
            throw std::invalid_argument("circle requires 1 number: radius");
        }
        ensure_end();
        return std::make_unique<Circle>(r);
    }
    if (kind == "rectangle") {
        double w = 0.0;
        double h = 0.0;
        if (!(iss >> w >> h)) {
            throw std::invalid_argument("rectangle requires 2 numbers: width height");
        }
        ensure_end();
        return std::make_unique<Rectangle>(w, h);
    }
    if (kind == "triangle") {
        double a = 0.0;
        double b = 0.0;
        double c = 0.0;
        if (!(iss >> a >> b >> c)) {
            throw std::invalid_argument("triangle requires 3 numbers: a b c");
        }
        ensure_end();
        return std::make_unique<Triangle>(a, b, c);
    }
    throw std::invalid_argument("Unknown shape type: " + kind);
}


int main() {
    std::vector<std::unique_ptr<Shape>> shapes;
    shapes.push_back(make_shape("circle 2"));
    shapes.push_back(make_shape("rectangle 3 5"));
    shapes.push_back(make_shape("triangle 3 4 5"));
    double total_area = 0.0;
    for (const auto& s : shapes) {
        total_area += s->area();
    }

    std::cout << "total area =" << total_area << '\n';

    std::sort(shapes.begin(), shapes.end(),
            [](const std::unique_ptr<Shape>& a, const std::unique_ptr<Shape>& b){
                return a->area() < b->area();
    });

    std::cout << "sorted shapes: \n";
    for (const auto& s : shapes){
        std::cout << *s << " ";
    }

    std::cout << "RTTI inspection:\n";
    for (const auto& s : shapes) {
        std::cout << "  dynamic type = " << typeid(*s).name();
        if (const auto* c = dynamic_cast<const Circle*>(s.get())) {
            std::cout << " -> Circle-only radius() = " << c->radius();
        }
        std::cout << '\n';
    }


    std::vector<std::unique_ptr<Shape>> copy;
    for (const auto& s : shapes) {
        copy.push_back(s->clone());
    }
    for (std::size_t i = 0; i < shapes.size(); ++i) {
        assert(shapes[i].get() != copy[i].get());
        assert(std::abs(shapes[i]->area() - copy[i]->area()) < 1e-12);
    }
    shapes.clear();
    assert(copy.size() == 3);
    std::cout << "Clone survived clearing original, count = " << copy.size() << '\n';

}
