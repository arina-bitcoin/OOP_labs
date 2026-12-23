#include <iostream>
#include <cstddef>

class IntArray {
    int* data_ = nullptr;
    std::size_t size_ = 0;
public:
    IntArray() = default;
    explicit IntArray(std::size_t n = 0) :
        data_(n > 0 ? new int[n] : nullptr), size_(n){}

    IntArray(std::initializer_list<int> init)
        : data_(init.size() > 0 ? new int[init.size()] : nullptr),
          size_(init.size()) {
        std::copy(init.begin(), init.end(), data_);
    }

    ~IntArray() {delete[] data_; }

    IntArray(const IntArray& other) :
        data_(other.size_ > 0 ? new int[other.size_] : nullptr), size_(other.size_){
        if (size_ > 0) {
            std::copy(other.data_, other.data_ + size_, data_);
        }
    }
    IntArray& operator=(const IntArray& other){
        if (this == &other) {return *this; }
        int* new_data = other.size_ > 0 ? new int[other.size_] : nullptr;
        if (other.size_ > 0 ){
            std::copy(other.data_, other.data_ + size_, data_);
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

    IntArray& operator=(IntArray&& other){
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

};