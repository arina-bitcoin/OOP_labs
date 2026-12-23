// Практическое задание: Строка с собственным буфером
// символы) в динамической памяти. Буфер хранится в умном указателе; стандартные строки и контейнеры для
// хранения символов внутри класса запрещены.
// Требования
// 1. Конструктор по умолчанию создаёт пустую строку; конструктор принимает stdastring „view".
// 2. Копирование глубокое: копия владеет своим буфером, изменение копии не влияет на оригинал;
// самоприсваивание корректно,
// 3. Перемещение забирает бубер; после перемешения источник пуст (размер 0) и безопасен для испольЗоВания
// и уничтожения. Перемещающие операции не бросают исключений.
// 4. Методы: размер, проверка на пустоту, получение значения в виде: string:
// 5. Операции: конкатенация (оператор "+' и "+*), проверка равенства, сравнение «меньше»
// (лексикографическое — по алфавиту).
// 6. Вывод в поток — содержимое строки.
// 7. Набор строк хранится в контейнере умных указателей и сортируется по алфавиту. Сырые указатели и
// ручное управление памятью запрещены.
// Что показать в main
// Создание строк, конкатенацию, вывод размера и значения.
// Копирование (изменение копии не меняет оригинал) и перемещение (источник пуст).
// • Проверку равенства и сравнение.
// • Набор строк в умных указателях, отсортированный по алфавиту.


#include <algorithm>
#include <cassert>
#include <compare>
#include <cstddef>
#include <iostream>
#include <memory>
#include <string>
#include <string_view>
#include <utility>
#include <vector>


class StringLite{
    std::size_t size_{0};
    std::unique_ptr<char[]> data_;
public:
    StringLite() noexcept = default;
    StringLite(std::string_view sv)
        : size_{sv.size()}, data_{sv.empty() ? nullptr : std::make_unique<char[]>(sv.size())} {
        if (size_ > 0) {
            std::copy(sv.begin(), sv.end(), data_.get());
        }
    }

    ~StringLite() = default;

    StringLite(const StringLite& other)
        : size_{other.size_},
          data_{other.size_ == 0 ? nullptr : std::make_unique<char[]>(other.size_)} {
        std::copy(other.data_.get(), other.data_.get() + other.size_, data_.get());
    }

    StringLite& operator=(const StringLite& other){
        if (this == &other){ return *this;}
        std::unique_ptr<char[]> new_data;
        if (other.size_ > 0){
            new_data = std::make_unique<char[]>(other.size_);
            std::copy(other.data_.get(), other.data_.get() + other.size_,
                      new_data.get());
        }
        data_ = std::move(new_data); //указатель умный !!!! 
        size_ = other.size_;
        return *this;
    }

    StringLite(StringLite&& other) noexcept : 
        size_(std::exchange(other.size_, 0)), 
        data_{std::move(other.data_)}{}

    StringLite& operator=(StringLite&& other) noexcept {
        if (this == &other) {
            return *this;
        }
        data_ = std::move(other.data_);
        size_ = std::exchange(other.size_, 0);
        return *this;
    }

    std::size_t size() const noexcept {return size_;}
    bool is_empty() const noexcept {return size_ == 0;}
    std::string to_string() const {
        return size_ == 0 ? "" : std::string{data_.get(), size_};
    }

    // copy & swap 

    // StringLite& operator=(StringLite other) noexcept {
    //     swap(other);
    //     return *this;
    // }
    //IntArray& operator=(const IntArray& other) {
    //     if (this != &other) {
    //         IntArray tmp{other};
    //         swap(tmp);
    //     }
    //     return *this;
    // }

    // void swap(StringLite& other) noexcept {
    //     std::swap(size_, other.size_);
    //     std::swap(data_, other.data_);
    // }

    StringLite& operator+=(const StringLite& rhs) {
        if (rhs.size_ == 0) {
            return *this;
        }
        const std::size_t new_size = size_ + rhs.size_;
        std::unique_ptr<char[]> next_data = std::make_unique<char[]>(new_size);
        std::copy(data_.get(), data_.get() + size_, next_data.get());
        std::copy(rhs.data_.get(), rhs.data_.get() + rhs.size_,
                  next_data.get() + size_);
        data_ = std::move(next_data);
        size_ = new_size;
        return *this;
    }
    friend StringLite operator+(StringLite lhs, const StringLite& rhs) {
        lhs += rhs;
        return lhs;
    }

    friend bool operator==(const StringLite& lhs, const StringLite& rhs) noexcept {
        return lhs.size_ == rhs.size_ &&
               std::equal(lhs.data_.get(), lhs.data_.get() + lhs.size_,
                          rhs.data_.get());
    }

    friend bool operator<(const StringLite& lhs, const StringLite& rhs) noexcept {
        return std::lexicographical_compare(
            lhs.data_.get(), lhs.data_.get() + lhs.size_,
            rhs.data_.get(), rhs.data_.get() + rhs.size_);
    }

    friend std::ostream& operator<<(std::ostream& os, const StringLite& s) {
        for (std::size_t i = 0; i < s.size_; ++i) {
            os << s.data_[i];
        }
        return os;
    }
};

int main() {
    StringLite empty_str;
    StringLite hello{"Hello"};
    StringLite world{std::string_view{", world!"}};
    StringLite greeting = hello + world;

    std::cout << "empty: \"" << empty_str << "\" (size=" << empty_str.size()
              << ", empty=" << std::boolalpha << empty_str.is_empty() << ")\n";
    std::cout << "greeting: \"" << greeting << "\" (size=" << greeting.size()
              << ", to_string=\"" << greeting.to_string() << "\")\n";

    StringLite original{"C++"};
    StringLite copy = original;
    copy += StringLite{"20"};
    copy = copy;

    std::cout << "original: \"" << original << "\", copy: \"" << copy << "\"\n";
    assert(original == StringLite{"C++"});
    assert(copy == StringLite{"C++20"});

    StringLite moved = std::move(copy);
    std::cout << "moved: \"" << moved << "\", source after move: \"" << copy
              << "\" (size=" << copy.size() << ")\n";
    assert(copy.is_empty() && copy.size() == 0);
    copy = StringLite{"reused"};
    assert(copy == StringLite{"reused"});

    StringLite a{"apple"};
    StringLite b{"banana"};
    std::cout << "a == b: " << (a == b) << ", a < b: " << (a < b) << '\n';
    assert(!(a == b) && (a < b));

    std::vector<std::unique_ptr<StringLite>> words;
    words.push_back(std::make_unique<StringLite>("pear"));
    words.push_back(std::make_unique<StringLite>("apple"));
    words.push_back(std::make_unique<StringLite>("orange"));
    words.push_back(std::make_unique<StringLite>("banana"));

    std::sort(words.begin(), words.end(),
              [](const std::unique_ptr<StringLite>& lhs,
                 const std::unique_ptr<StringLite>& rhs) noexcept {
                  return *lhs < *rhs;
              });

    std::cout << "sorted:";
    for (const auto& w : words) {
        std::cout << ' ' << *w;
    }
    std::cout << '\n';
}

