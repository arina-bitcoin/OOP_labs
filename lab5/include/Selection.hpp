#pragma once 

#include <memory>
#include <cstddef>
#include "Product.hpp"

class Selection {
private:
    std::unique_ptr<std::weak_ptr<Product>[]> dynamicProductList_;
    std::size_t size_ = 0;
    std::size_t capacity_ = 0;
    void resize();

public:
    Selection() = default;
    ~Selection() = default;
    Selection(const Selection& other);
    Selection& operator=(const Selection& other);
    Selection(Selection&& other) noexcept;
    Selection& operator=(Selection&& other) noexcept;

    void add(const std::weak_ptr<Product>& product);

    std::weak_ptr<Product>& operator[](std::size_t index);
    const std::weak_ptr<Product>& operator[](std::size_t index) const;

    std::size_t size() const { return size_; }
    std::size_t capacity() const { return capacity_; }
    bool empty() const { return size_ == 0; }

    void print() const;
};