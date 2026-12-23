// 2. Обыкновенная дробь Fraction

// Сложность: базовая–средняя.
// Создайте класс дроби с автоматической нормализацией.
// Требования

// Хранить числитель и знаменатель.
// Инвариант:
// знаменатель положителен;
// дробь сокращена на gcd;
// ноль представляется как 0/1.
// Конструктор по умолчанию создаёт ноль.
// Конструктор принимает числитель и знаменатель; нулевой знаменатель запрещён.
// Статические методы: from_integer() и from_mixed(whole, numerator, denominator).
// Реализовать +, -, *, / и соответствующие составные операторы.
// Реализовать == и <.
// Выводить 3/4, а целое значение — как 5.
// Реализовать reciprocal(); для нуля бросать std::domain_error.
// В main

// показать, что 2/4 + 1/2 == 1;
// проверить отрицательные дроби;
// найти сумму набора;
// отсортировать дроби по возрастанию;
// проверить деление на нулевую дробь.
// Усложнение: реализуйте проверку переполнения до выполнения умножения числителей и знаменателей.

#include <algorithm>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <numeric>
#include <stdexcept>
#include <vector>

class Fraction {
    std::int64_t num_ = 0;
    std::int64_t den_ = 1;

    static constexpr std::int64_t kMin = std::numeric_limits<std::int64_t>::min();
    static constexpr std::int64_t kMax = std::numeric_limits<std::int64_t>::max();

    static std::uint64_t abs_u64(std::int64_t value) noexcept {
        if (value >= 0) {
            return static_cast<std::uint64_t>(value);
        }
        return static_cast<std::uint64_t>(-(value + 1)) + 1ULL;
    }

    static std::int64_t checked_neg(std::int64_t value) {
        if (value == kMin) {
            throw std::overflow_error("Integer overflow on negation");
        }
        return -value;
    }

    static std::int64_t checked_mul(std::int64_t a, std::int64_t b) {
        if (a == 0 || b == 0) {
            return 0;
        }
        if (a > 0) {
            if ((b > 0 && a > kMax / b) || (b < 0 && b < kMin / a)) {
                throw std::overflow_error("Integer overflow on multiplication");
            }
        } else {
            if ((b > 0 && a < kMin / b) || (b < 0 && a < kMax / b)) {
                throw std::overflow_error("Integer overflow on multiplication");
            }
        }
        return a * b;
    }

    void normalize() {
        if (den_ == 0) {
            throw std::invalid_argument("Division by zero");
        }
        if (num_ == 0) {
            den_ = 1;
            return;
        }
        if (den_ < 0) {
            num_ = checked_neg(num_);
            den_ = checked_neg(den_);
        }

        std::int64_t g = static_cast<std::int64_t>(std::gcd(abs_u64(num_), abs_u64(den_)));
        num_ /= g;
        den_ /= g;
    }

public:
    Fraction() noexcept = default;
    Fraction(std::int64_t num, std::int64_t den) : num_(num), den_(den) {
        normalize();
    }

    static Fraction from_integer(std::int64_t value) {
        return Fraction(value, 1);
    }

    static Fraction from_mixed(std::int64_t whole, std::int64_t num, std::int64_t den) {
        Fraction frac(num, den);
        Fraction w = from_integer(whole);
        if (whole != 0 && frac.num_ < 0) {
            throw std::invalid_argument("Fractional part must be non-negative");
        }
        return whole < 0 ? w - frac : w + frac;
    }

    Fraction reciprocal() const {
        if (num_ == 0) {
            throw std::domain_error("Cannot take reciprocal of zero");
        }
        return Fraction(den_, num_);
    }

    Fraction& operator+=(const Fraction& other) {
        std::int64_t left = checked_mul(num_, other.den_);
        std::int64_t right = checked_mul(other.num_, den_);
        if ((right > 0 && left > kMax - right) || (right < 0 && left < kMin - right)) {
            throw std::overflow_error("Integer overflow on addition");
        }
        std::int64_t new_den = checked_mul(den_, other.den_);
        num_ = left + right;
        den_ = new_den;
        normalize();
        return *this;
    }

    Fraction& operator-=(const Fraction& other) {
        std::int64_t left = checked_mul(num_, other.den_);
        std::int64_t right = checked_mul(other.num_, den_);
        if ((right < 0 && left > kMax + right) || (right > 0 && left < kMin + right)) {
            throw std::overflow_error("Integer overflow on subtraction");
        }
        std::int64_t new_den = checked_mul(den_, other.den_);
        num_ = left - right;
        den_ = new_den;
        normalize();
        return *this;
    }

    Fraction& operator*=(const Fraction& other) {
        std::int64_t new_num = checked_mul(num_, other.num_);
        std::int64_t new_den = checked_mul(den_, other.den_);
        num_ = new_num;
        den_ = new_den;
        normalize();
        return *this;
    }

    Fraction& operator/=(const Fraction& other) {
        return (*this *= other.reciprocal());
    }

    Fraction operator-() const {
        return Fraction(checked_neg(num_), den_);
    }

    friend Fraction operator-(Fraction left, const Fraction& right) {
        return left -= right;
    }

    friend Fraction operator+(Fraction left, const Fraction& right) {
        return left += right;
    }

    friend Fraction operator*(Fraction left, const Fraction& right) {
        return left *= right;
    }

    friend Fraction operator/(Fraction left, const Fraction& right) {
        return left /= right;
    }

    friend bool operator==(const Fraction& lhs, const Fraction& rhs) noexcept {
        return lhs.num_ == rhs.num_ && lhs.den_ == rhs.den_;
    }

    friend bool operator<(const Fraction& lhs, const Fraction& rhs) {
        return checked_mul(lhs.num_, rhs.den_) < checked_mul(lhs.den_, rhs.num_);
    }

    friend std::ostream& operator<<(std::ostream& os, const Fraction& f) {
        if (f.den_ == 1) {
            return os << f.num_;
        }
        return os << f.num_ << '/' << f.den_;
    }
};

int main() {
    Fraction s = Fraction(2, 4) + Fraction(1, 2);
    std::cout << "2/4 + 1/2 = " << s
              << " (== 1: " << std::boolalpha << (s == Fraction::from_integer(1)) << ")\n";

    Fraction n1(3, -6);
    Fraction n2 = Fraction::from_mixed(-1, 1, 4);
    std::cout << "3/-6 = " << n1 << ", -1 1/4 = " << n2 << ", diff = " << (n1 - n2) << '\n';

    std::vector<Fraction> items = {
        Fraction(3, 4),
        Fraction(-1, 2),
        Fraction::from_mixed(1, 1, 3),
        Fraction(1, 6),
        Fraction(-5, 4)
    };
    Fraction total;
    for (const auto& f : items) {
        total += f;
    }
    std::cout << "Sum = " << total << '\n';

    std::sort(items.begin(), items.end());
    std::cout << "Sorted:";
    for (const auto& f : items) {
        std::cout << ' ' << f;
    }
    std::cout << '\n';

    try {
        std::cout << (Fraction(1, 3) / Fraction()) << '\n';
    } catch (const std::domain_error& e) {
        std::cout << "Division by zero: " << e.what() << '\n';
    }

    try {
        std::cout << (Fraction(1'000'000'000'000LL, 1) * Fraction(1'000'000'000'000LL, 1)) << '\n';
    } catch (const std::overflow_error& e) {
        std::cout << "Overflow caught: " << e.what() << '\n';
    }
}
