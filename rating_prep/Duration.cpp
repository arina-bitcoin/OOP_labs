#include <algorithm>
#include <iomanip>
#include <iostream>
#include <limits>
#include <memory>
#include <stdexcept>
#include <vector>

class Duration {
private:
    long long totalSeconds_;

    static void validateComponents(long long h, int m, int s) {
        if (h < 0 || m < 0 || s < 0) {
            throw std::invalid_argument("Компоненты длительности не могут быть отрицательными.");
        }
        if (m >= 60 || s >= 60) {
            throw std::invalid_argument("Минуты и секунды должны быть в диапазоне [0, 59].");
        }
        const long long maxHours =
            (std::numeric_limits<long long>::max() - (static_cast<long long>(m) * 60 + s)) / 3600;
        if (h > maxHours) {
            throw std::overflow_error("Слишком большое число часов для long long.");
        }
    }

public:
    // 2. Конструктор по умолчанию и конструктор (часы, минуты, секунды)
    Duration() : totalSeconds_(0) {}

    Duration(long long h, int m, int s) {
        validateComponents(h, m, s);
        totalSeconds_ = h * 3600 + static_cast<long long>(m) * 60 + s;
    }

    // 3. Статический метод создания из общего числа секунд
    static Duration fromTotalSeconds(long long seconds) {
        if (seconds < 0) {
            throw std::invalid_argument("Общее число секунд не может быть отрицательным.");
        }
        Duration d;
        d.totalSeconds_ = seconds;
        return d;
    }

    // 1. Компоненты и общее число секунд
    long long hours() const { return totalSeconds_ / 3600; }
    int minutes() const { return static_cast<int>((totalSeconds_ % 3600) / 60); }
    int seconds() const { return static_cast<int>(totalSeconds_ % 60); }
    long long totalSeconds() const { return totalSeconds_; }

    // 4. Сложение, вычитание и умножение на целое (в обоих порядках)
    Duration operator+(const Duration& other) const {
        if (totalSeconds_ > std::numeric_limits<long long>::max() - other.totalSeconds_) {
            throw std::overflow_error("Переполнение при сложении длительностей.");
        }
        return fromTotalSeconds(totalSeconds_ + other.totalSeconds_);
    }

    Duration operator-(const Duration& other) const {
        if (totalSeconds_ < other.totalSeconds_) {
            throw std::invalid_argument("Результат вычитания не может быть отрицательным.");
        }
        return fromTotalSeconds(totalSeconds_ - other.totalSeconds_);
    }

    Duration operator*(long long multiplier) const {
        if (multiplier < 0) {
            throw std::invalid_argument("Множитель не может быть отрицательным.");
        }
        if (multiplier > 0 && totalSeconds_ > std::numeric_limits<long long>::max() / multiplier) {
            throw std::overflow_error("Переполнение при умножении длительности.");
        }
        return fromTotalSeconds(totalSeconds_ * multiplier);
    }

    friend Duration operator*(long long multiplier, const Duration& d) {
        return d * multiplier;
    }

    // 5. Проверка равенства и сравнение «меньше»
    bool operator==(const Duration& other) const {
        return totalSeconds_ == other.totalSeconds_;
    }

    bool operator<(const Duration& other) const {
        return totalSeconds_ < other.totalSeconds_;
    }

    // 6. Вывод в поток в формате ЧЧ:ММ:СС с ведущими нулями (без порчи fill потока)
    friend std::ostream& operator<<(std::ostream& os, const Duration& d) {
        const char prevFill = os.fill('0');
        os << std::setw(2) << d.hours() << ':'
           << std::setw(2) << d.minutes() << ':'
           << std::setw(2) << d.seconds();
        os.fill(prevFill);
        return os;
    }
};

int main() {
    // Создание
    const Duration d1(1, 45, 30);
    const Duration d2(0, 30, 45);
    const Duration zero;
    const Duration fromSec = Duration::fromTotalSeconds(3661);

    std::cout << "Создание:\n"
              << "  d1      = " << d1 << '\n'
              << "  d2      = " << d2 << '\n'
              << "  zero    = " << zero << '\n'
              << "  fromSec = " << fromSec << "\n\n";

    // Арифметика и общее число секунд
    const Duration sum = d1 + d2;
    const Duration diff = d1 - d2;
    const Duration multRight = d2 * 3;
    const Duration multLeft = 2 * d2;

    std::cout << "Арифметика:\n"
              << "  " << d1 << " + " << d2 << " = " << sum
              << " (всего секунд: " << sum.totalSeconds() << ")\n"
              << "  " << d1 << " - " << d2 << " = " << diff << '\n'
              << "  " << d2 << " * 3 = " << multRight << '\n'
              << "  2 * " << d2 << " = " << multLeft << "\n\n";

    // Сравнение
    std::cout << "Сравнение:\n"
              << "  d1 == d2: " << (d1 == d2 ? "да" : "нет") << '\n'
              << "  d1 == Duration::fromTotalSeconds(6330): "
              << (d1 == Duration::fromTotalSeconds(6330) ? "да" : "нет") << '\n'
              << "  d2 < d1:  " << (d2 < d1 ? "да" : "нет") << "\n\n";

    // 7. Контейнер умных указателей (без сырых указателей)
    std::vector<std::unique_ptr<Duration>> items;
    items.push_back(std::make_unique<Duration>(1, 45, 30));
    items.push_back(std::make_unique<Duration>(0, 30, 45));
    items.push_back(std::make_unique<Duration>(3, 10, 5));
    items.push_back(std::make_unique<Duration>(0, 5, 0));

    Duration total;
    for (const auto& item : items) {
        if (!item) {
            throw std::invalid_argument("В контейнере встретился пустой указатель.");
        }
        total = total + *item;
    }

    std::sort(items.begin(), items.end(),
              [](const std::unique_ptr<Duration>& a, const std::unique_ptr<Duration>& b) {
                  if (!a || !b) {
                      return static_cast<bool>(b); // пустые элементы уходят в начало без разыменования
                  }
                  return *a < *b;
              });

    std::cout << "Набор в unique_ptr:\n"
              << "  Суммарная длительность: " << total
              << " (" << total.totalSeconds() << " сек)\n"
              << "  После сортировки:\n";
    for (const auto& item : items) {
        if (item) {
            std::cout << "    " << *item << '\n';
        }
    }
    std::cout << '\n';

    // Обработка ошибочных ситуаций
    std::cout << "Обработка ошибок:\n";
    auto runInvalid = [](const char* title, auto&& action) {
        try {
            action();
        } catch (const std::exception& e) {
            std::cout << "  " << title << " -> " << e.what() << '\n';
        }
    };

    runInvalid("минуты = 60", [] { (void)Duration(1, 60, 0); });
    runInvalid("отрицательные секунды", [] { (void)Duration::fromTotalSeconds(-10); });
    runInvalid("d2 - d1", [&] { (void)(d2 - d1); });
    runInvalid("d1 * (-2)", [&] { (void)(d1 * -2); });

    return 0;
}
