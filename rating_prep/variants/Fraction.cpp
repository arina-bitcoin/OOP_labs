// Задание: рациональная дробь — 
// Fraction
// Создай класс Fraction для работы с дробями вида:
// \frac{a}{b},
// где a — числитель, b — знаменатель.
// Требования
// 1. Дробь хранится в виде двух закрытых целых полей:
// 2. Конструктор по умолчанию создаёт дробь 0/1.
// 3. Конструктор с параметрами принимает числитель и знаменатель. Если знаменатель равен нулю, выбрасывается std::invalid_argument.
// 4. После создания и каждой арифметической операции дробь должна быть сокращена, а знаменатель — положительным:
// 5. Реализовать методы получения числителя и знаменателя.
// 6. Перегрузить операции:
// a + b
// a - b
// a * b
// a / b
// a == b
// 7. a < b
// При делении на нулевую дробь выбрасывать std::invalid_argument.
// 8. Перегрузить вывод в поток:
// 9. В main хранить набор дробей в контейнере умных указателей:
// std::vector<std::unique_ptr<Fraction>>
// Вычислить сумму всех дробей и отсортировать их по возрастанию.


// Что показать в 

// main
// 1/2 + 1/3 = 5/6
// 1/2 - 1/3 = 1/6
// 1/2 * 1/3 = 1/6
// 1/2 / 1/3 = 3/2
// Также показать:

// • сокращение дроби;
// • сравнение дробей;
// • сумму и сортировку набора дробей;
// • обработку создания дроби с нулевым знаменателем и деления на нулевую дробь.

// Для тренировки считай, что все промежуточные арифметические результаты помещаются в выбранный тип. Для сокращения можно использовать std::gcd из заголовка <numeric>.

// По теории: что такое абстракция данных и как типо привести пример класса: клиент работает через интерфейс с классом, если данные закрыты

#include <algorithm>
#include <cstdint>
#include <iostream>
#include <memory>
#include <numeric>
#include <stdexcept>
#include <vector>

class Fraction {
public:
    Fraction() = default;

    explicit Fraction(std::int64_t numerator,
                      std::int64_t denominator = 1)
        : num_(numerator), den_(denominator) {
        normalize();
    }

    std::int64_t numerator() const noexcept { return num_; }
    std::int64_t denominator() const noexcept { return den_; }

    Fraction& operator+=(const Fraction& other) {
        num_ = num_ * other.den_ + other.num_ * den_;
        den_ *= other.den_;
        normalize();
        return *this;
    }

    Fraction& operator-=(const Fraction& other) {
        num_ = num_ * other.den_ - other.num_ * den_;
        den_ *= other.den_;
        normalize();
        return *this;
    }

    Fraction& operator*=(const Fraction& other) {
        num_ *= other.num_;
        den_ *= other.den_;
        normalize();
        return *this;
    }

    Fraction& operator/=(const Fraction& other) {
        if (other.num_ == 0) {
            throw std::invalid_argument("Деление на нулевую дробь");
        }

        num_ *= other.den_;
        den_ *= other.num_;
        normalize();
        return *this;
    }

    bool operator==(const Fraction& other) const {
        return num_ == other.num_ && den_ == other.den_;
    };

    bool operator<(const Fraction& other) const {
        return num_ * other.den_ < other.num_ * den_;
    }

private:
    void normalize() {
        if (den_ == 0) {
            throw std::invalid_argument("Знаменатель не может быть нулём");
        }
        if (num_ == 0) {
            den_ = 1;
            return;
        }
        if (den_ < 0) {
            num_ = -num_;
            den_ = -den_;
        }
        const std::int64_t divisor = std::gcd(num_, den_);
        num_ /= divisor;
        den_ /= divisor;
    }

    std::int64_t num_ = 0;
    std::int64_t den_ = 1;
};

Fraction operator+(Fraction lhs, const Fraction& rhs) {
    return lhs += rhs;
}

Fraction operator-(Fraction lhs, const Fraction& rhs) {
    return lhs -= rhs;
}

Fraction operator*(Fraction lhs, const Fraction& rhs) {
    return lhs *= rhs;
}

Fraction operator/(Fraction lhs, const Fraction& rhs) {
    return lhs /= rhs;
}

std::ostream& operator<<(std::ostream& out, const Fraction& fraction) {
    return out << fraction.numerator()
               << '/' << fraction.denominator();
}

int main() {
    const Fraction a{1, 2};
    const Fraction b{3, 4};
    const Fraction same_as_a{2, 4};

    std::cout << "a = " << a << ", b = " << b << '\n';
    std::cout << "a + b = " << a + b << '\n';
    std::cout << "a - b = " << a - b << '\n';
    std::cout << "a * b = " << a * b << '\n';
    std::cout << "a / b = " << a / b << '\n';

    std::cout << "2/4 сокращается до " << same_as_a << '\n';
    std::cout << "a == 2/4: " << (a == same_as_a) << '\n';
    std::cout << "a < b: " << (a < b) << '\n';

    std::vector<std::unique_ptr<Fraction>> fractions;
    fractions.push_back(std::make_unique<Fraction>(2, 3));
    fractions.push_back(std::make_unique<Fraction>(1, 4));
    fractions.push_back(std::make_unique<Fraction>(5, 6));
    fractions.push_back(std::make_unique<Fraction>(-1, 2));

    Fraction sum;
    for (const auto& fraction : fractions) {
        sum += *fraction;
    }
    std::cout << "Сумма набора: " << sum << '\n';

    std::sort(fractions.begin(), fractions.end(),
              [](const auto& lhs, const auto& rhs) {
                  return *lhs < *rhs;
              });

    std::cout << "После сортировки: ";
    for (const auto& fraction : fractions) {
        std::cout << *fraction << ' ';
    }
    std::cout << '\n';

    try {
        const Fraction invalid{1, 0};
        std::cout << invalid;
    } catch (const std::invalid_argument& error) {
        std::cerr << "Ошибка: " << error.what() << '\n';
    }

    try {
        const Fraction zero{0};
        std::cout << a / zero;
    } catch (const std::invalid_argument& error) {
        std::cerr << "Ошибка: " << error.what() << '\n';
    }
}