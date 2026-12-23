// 5. Динамический массив IntArray

// Сложность: выше средней.
// Реализуйте упрощённый аналог std::vector<int> с фиксированной после создания длиной.
// Требования

// Поля: указатель на буфер и размер.
// Конструкторы:
// по умолчанию;
// IntArray(size, value);
// из std::initializer_list<int>.
// Реализовать деструктор, копирующий и перемещающий конструкторы.
// Копирующее и перемещающее присваивание оформить через copy-and-swap либо раздельно и обосновать выбор.
// Move-операции пометить noexcept.
// Перемещённый объект оставить в корректном состоянии.
// Реализовать size, empty, at, operator[], begin, end.
// Реализовать:
// += как конкатенацию;
// + через +=;
// умножение на целое как повторение массива;
// == и лексикографическое <.
// Реализовать swap и вывод в поток.
// В main

// проверить независимость копий;
// проверить самоприсваивание;
// проверить перемещение и состояние источника;
// отсортировать набор массивов;
// объединить все массивы в один;
// проверить at() за границей.

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <initializer_list>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

class IntArray {
    int* data_ = nullptr;
    std::size_t size_ = 0;
public:
    IntArray() = default;
    explicit IntArray(std::size_t n, std::size_t value = 0) :
        data_(n > 0 ? new int[n] : nullptr), size_(n){
            if (size_ > 0) {
                for (std::size_t i = 0; i < size_; i++){
                    data_[i] = value;
                }
            }
        }

    IntArray(std::initializer_list<int> init)
        : data_(init.size() > 0 ? new int[init.size()] : nullptr),
          size_(init.size()) {
        if (size_ > 0){
            std::copy(init.begin(), init.end(), data_);
    
        }
    }

    ~IntArray() {delete[] data_; }

    IntArray(const IntArray& other) :
        data_(other.size_ > 0 ? new int[other.size_] : nullptr), size_(other.size_){
        if (size_ > 0) {
            std::copy(other.data_, other.data_ + size_, data_);
        }
    }
    IntArray& operator=(const IntArray& other) {
        if (this == &other) {
            return *this;
        }
        int* new_data = other.size_ > 0 ? new int[other.size_] : nullptr;
        if (other.size_ > 0) {
            std::copy(other.data_, other.data_ + other.size_, new_data);
        }
        delete[] data_;
        data_ = new_data;
        size_ = other.size_;
        return *this;
    }
    
    IntArray(IntArray&& other) noexcept : data_(other.data_), size_(other.size_){
        other.data_ = nullptr;
        other.size_ = 0;
    }

    IntArray& operator=(IntArray&& other) noexcept {
        if (this != &other) {
            delete[] data_;
            data_ = other.data_;
            size_ = other.size_;
            other.data_ = nullptr;
            other.size_ = 0;
        }
        return *this;
    }

    // copy & swap 

    // IntArray& operator=(IntArray other){
    //     swap(other);
    //     return *this;
    // }
    // void swap(IntArray& other) noexcept{
    //     std::swap(size_, other.size_);
    //     std::swap(data_, other.data_);
    // }

    std::size_t size() const noexcept { return size_; }
    bool empty() const noexcept { return size_ == 0; }

    int& operator[](std::size_t index) noexcept { return data_[index]; }
    const int& operator[](std::size_t index) const noexcept { return data_[index]; }

    int& at(std::size_t index) {
        if (index >= size_) {
            throw std::out_of_range("IntArray::at: index out of range");
        }
        return data_[index];
    }

    const int& at(std::size_t index) const {
        if (index >= size_) {
            throw std::out_of_range("IntArray::at: index out of range");
        }
        return data_[index];
    }

    int* begin() noexcept { return data_; }
    const int* begin() const noexcept { return data_; }
    int* end() noexcept { return data_ + size_; }
    const int* end() const noexcept { return data_ + size_; }

    IntArray&operator+=(const IntArray& other) {
        if (other.size_ == 0) {
            return *this;
        }
        if (size_ > std::numeric_limits<std::size_t>::max() - other.size_) {
            throw std::overflow_error("IntArray size overflow");
        }
        std::size_t new_size = size_ + other.size_;
        int* new_data = new int[new_size];
        if (size_ > 0) {
            std::copy(data_, data_ + size_, new_data);
        }
        std::copy(other.data_, other.data_ + other.size_, new_data + size_);
        delete[] data_;
        data_ = new_data;
        size_ = new_size;
        return *this;
    }

    friend IntArray operator+(IntArray lhs, const IntArray& rhs) {
        lhs += rhs;
        return lhs;
    }

    friend bool operator==(const IntArray& a, const IntArray& b) noexcept {
        return a.size_ == b.size_ && std::equal(a.begin(), a.end(), b.begin());
    }

    friend bool operator<(const IntArray& a, const IntArray& b) noexcept {
        return std::lexicographical_compare(a.begin(), a.end(), b.begin(), b.end());
    }

    friend std::ostream& operator<<(std::ostream& os, const IntArray& arr){
        os << '[';
        for (std::size_t i= 0; i < arr.size_; i++){
            if (i > 0){
                os << ", ";
            }
            os << arr.data_[i];
        }
        return os << ']';
    }

    friend IntArray operator*(const IntArray& arr, std::size_t c){
        if (c == 0 || arr.size_ == 0){
            return {};
        }
        if (arr.size_ > std::numeric_limits<std::size_t>::max() / c) {
            throw std::overflow_error("IntArray repeat size overflow");
        }
        IntArray result(arr.size_ * c);
        for (std::size_t i = 0; i < c; ++i) {
            std::copy(arr.begin(), arr.end(), result.data_ + i * arr.size_);
        }
        return result;
    }

    friend IntArray operator*(std::size_t count, const IntArray& arr) {
        return arr * count;
    }


};



int main() {
    // 1. Независимость копий
    IntArray orig{1, 2, 3};
    IntArray copy(orig);
    copy[0] = 99;
    assert(orig[0] == 1 && copy[0] == 99);
    std::cout << "orig = " << orig << ", copy = " << copy << '\n';

    // 2. Самоприсваивание (копирование и конкатенация)
    IntArray& self_ref = orig;
    orig = self_ref;
    assert((orig == IntArray{1, 2, 3}));
    orig += orig;
    assert((orig == IntArray{1, 2, 3, 1, 2, 3}));
    std::cout << "after self ops = " << orig << '\n';

    // 3. Перемещение и состояние источника
    IntArray source{10, 20};
    IntArray moved(std::move(source));
    assert(source.empty() && source.size() == 0);
    assert(source.begin() == source.end());
    assert((moved == IntArray{10, 20}));
    std::cout << "moved = " << moved << ", source = " << source << '\n';

    // 4. Повторение и сортировка набора массивов
    std::vector<IntArray> arrays{
        IntArray{3, 1},
        IntArray(2, 5),
        IntArray{1, 2} * 2,
        IntArray{1, 2}
    };
    std::sort(arrays.begin(), arrays.end());
    std::cout << "sorted:\n";
    for (const auto& a : arrays) {
        std::cout << "  " << a << '\n';
    }

    // 5. Объединение всех массивов в один
    IntArray combined;
    for (const auto& a : arrays) {
        combined += a;
    }
    std::cout << "combined = " << combined << '\n';

    // 6. Проверка at() за границей
    bool caught = false;
    try {
        (void)combined.at(combined.size());
    } catch (const std::out_of_range& e) {
        caught = true;
        std::cout << "caught expected exception: " << e.what() << '\n';
    }
    assert(caught);
}