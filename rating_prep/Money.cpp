// . Денежная сумма Money

// Сложность: базовая.
// Создайте класс денежной суммы, хранящий значение в копейках.
// Требования

// Хранить только общее число копеек в std::int64_t.
// Предоставить методы rubles(), kopecks() и total_kopecks().
// Конструктор по умолчанию создаёт нулевую сумму.
// Конструктор принимает рубли и копейки; копейки должны находиться в диапазоне 0..99.
// Статический метод from_kopecks() создаёт сумму из общего числа копеек.
// Реализовать сложение, вычитание и умножение на неотрицательное целое.
// Реализовать ==, !=, <.
// Выводить сумму как 12,05 ₽.
// Проверять отрицательный результат вычитания и арифметическое переполнение.

// В main

// сложить 12,59 ₽ + 3,42 ₽ = 16,01 ₽;
// вычесть меньшую сумму из большей;
// попытаться получить отрицательный результат;
// вычислить общую стоимость набора товаров;
// отсортировать товары по цене.

#include <algorithm>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
#include <vector>

class Money {
    std::int64_t totalKopecks_ = 0;
    static constexpr std::int64_t kMax = std::numeric_limits<std::int64_t>::max();

    static void validate(std::int64_t rub, std::int64_t kopeck) {
        if (rub < 0 || kopeck < 0) {
            throw std::invalid_argument("MUST NOT BE NEGATIVE");
        }
        if (kopeck >= 100) {
            throw std::invalid_argument("TOO MUCH");
        }
    }

    static std::int64_t checked_add(std::int64_t a, std::int64_t b) {
        if (a > kMax - b) {
            throw std::overflow_error("Integer overflow on money addition");
        }
        return a + b;
    }

    static std::int64_t checked_mul(std::int64_t a, std::int64_t factor) {
        if (factor < 0) {
            throw std::invalid_argument("Multiplier must be non-negative");
        }
        if (a == 0 || factor == 0) {
            return 0;
        }
        if (a > kMax / factor) {
            throw std::overflow_error("Integer overflow on money multiplication");
        }
        return a * factor;
    }

public:
    Money() noexcept = default;

    Money(std::int64_t rub, std::int64_t kopeck) {
        validate(rub, kopeck);
        if (rub > (kMax - kopeck) / 100) {
            throw std::overflow_error("Integer overflow on money creation");
        }
        totalKopecks_ = rub * 100 + kopeck;
    }

    std::int64_t rubles() const noexcept {
        return totalKopecks_ / 100;
    }

    std::int64_t kopecks() const noexcept {
        return totalKopecks_ % 100;
    }

    std::int64_t total_kopecks() const noexcept {
        return totalKopecks_;
    }

    static Money from_kopecks(std::int64_t kopecks) {
        if (kopecks < 0) {
            throw std::invalid_argument("MUST NOT BE NEGATIVE");
        }
        Money result;
        result.totalKopecks_ = kopecks;
        return result;
    }

    Money& operator+=(const Money& other) {
        totalKopecks_ = checked_add(totalKopecks_, other.totalKopecks_);
        return *this;
    }

    Money& operator-=(const Money& other) {
        if (totalKopecks_ < other.totalKopecks_) {
            throw std::underflow_error("Money subtraction result cannot be negative");
        }
        totalKopecks_ -= other.totalKopecks_;
        return *this;
    }

    Money& operator*=(std::int64_t factor) {
        totalKopecks_ = checked_mul(totalKopecks_, factor);
        return *this;
    }

    friend Money operator+(Money lhs, const Money& rhs) {
        return lhs += rhs;
    }

    friend Money operator-(Money lhs, const Money& rhs) {
        return lhs -= rhs;
    }

    friend Money operator*(Money lhs, std::int64_t factor) {
        return lhs *= factor;
    }

    friend Money operator*(std::int64_t factor, Money rhs) {
        return rhs *= factor;
    }

    bool operator==(const Money& other) const noexcept {
        return totalKopecks_ == other.totalKopecks_;
    };

    bool operator!=(const Money& other) const noexcept {
        return !(*this == other);
    }

    bool operator<(const Money& other) const noexcept {
        return totalKopecks_ < other.totalKopecks_;
    }

    friend std::ostream& operator<<(std::ostream& os, const Money& m) {
        os << m.rubles() << ',';
        if (m.kopecks() < 10) {
            os << '0';
        }
        return os << m.kopecks() << " ₽";
    }
};

struct Item {
    std::string name;
    Money price;
};

int main() {
    assert((Money{12, 59} + Money{3, 42} == Money{16, 1}));
    assert((Money{16, 1} - Money{3, 42} == Money{12, 59}));
    assert((Money{1, 5}.kopecks() == 5));
    assert((Money{1, 5}.rubles() == 1));
    assert((Money{1, 5}.total_kopecks() == 105));

    // 1. 12,59 ₽ + 3,42 ₽ = 16,01 ₽
    Money sum = Money(12, 59) + Money(3, 42);
    std::cout << "12,59 ₽ + 3,42 ₽ = " << sum
              << " (== 16,01 ₽: " << std::boolalpha << (sum == Money(16, 1)) << ")\n";

    // 2. Вычитание меньшей суммы из большей
    Money diff = Money(16, 1) - Money(3, 42);
    std::cout << "16,01 ₽ - 3,42 ₽ = " << diff << '\n';

    // 3. Отрицательный результат вычитания
    try {
        Money bad = Money(3, 42) - Money(12, 59);
        std::cout << bad << '\n';
    } catch (const std::underflow_error& e) {
        std::cout << "Negative result caught: " << e.what() << '\n';
    }

    // 4. Переполнение и некорректный множитель (со строгой гарантией сохранности)
    auto maxMoney = Money::from_kopecks(std::numeric_limits<std::int64_t>::max());
    try {
        maxMoney += Money{0, 1};
    } catch (const std::overflow_error& e) {
        std::cout << "Addition overflow: " << e.what() << '\n';
    }
    assert(maxMoney.total_kopecks() == std::numeric_limits<std::int64_t>::max());

    auto sample = Money::from_kopecks(100);
    try {
        sample *= -2;
    } catch (const std::invalid_argument& e) {
        std::cout << "Invalid multiplier: " << e.what() << '\n';
    }
    assert(sample.total_kopecks() == 100);

    // 5. Общая стоимость и сортировка товаров
    std::vector<Item> items = {
        {"Хлеб", Money(54, 90)},
        {"Молоко", Money(89, 5)},
        {"Сыр", Money(249, 99)},
        {"Спички", Money(4, 50)}
    };
    Money total;
    for (const auto& item : items) {
        total += item.price;
    }
    std::cout << "Total cost = " << total << " (2x = " << (2 * total) << ")\n";

    std::sort(items.begin(), items.end(), [](const Item& a, const Item& b) {
        return a.price < b.price;
    });

    for (const auto& item : items) {
        std::cout << item.name << ": " << item.price << '\n';
    }
}
