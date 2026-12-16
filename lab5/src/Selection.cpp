#include <iostream>
#include "Selection.hpp"

Selection::Selection(const Selection &other) : size_(other.size_), capacity_(other.capacity_) {
    if (capacity_ > 0) {
        dynamicProductList_ = std::make_unique<std::weak_ptr<Product>[]>(capacity_);
        for (std::size_t i = 0; i < size_; ++i)
            dynamicProductList_[i] = other.dynamicProductList_[i];
    }
}

Selection& Selection::operator=(const Selection& other) {
    if (this != &other) {
        Selection temp(other); 
        std::swap(dynamicProductList_, temp.dynamicProductList_);
        std::swap(size_, temp.size_);
        std::swap(capacity_, temp.capacity_);
    }
    return *this;
}

Selection::Selection(Selection&& other) noexcept
    : dynamicProductList_(std::move(other.dynamicProductList_)),
      size_(other.size_),
      capacity_(other.capacity_) {
    other.size_ = 0;
    other.capacity_ = 0;
}


Selection& Selection::operator=(Selection&& other) noexcept {
    if (this != &other) {
        dynamicProductList_ = std::move(other.dynamicProductList_);
        size_ = other.size_;
        capacity_ = other.capacity_;

        other.size_ = 0;
        other.capacity_ = 0;
    }
    return *this;
}

const std::weak_ptr<Product>& Selection::operator[](std::size_t index) const{
    return dynamicProductList_[index];
}

std::weak_ptr<Product>& Selection::operator[](std::size_t index) {
    return dynamicProductList_[index];
}

void Selection::resize(){
    if (size_ == 0){
        capacity_ = 2;
    } else {
        capacity_ *= 2;
    }
    auto newList = std::make_unique<std::weak_ptr<Product>[]>(capacity_);
    for (std::size_t i = 0; i < size_; ++i) {
        newList[i] = std::move(dynamicProductList_[i]);
    }
    dynamicProductList_ = std::move(newList);
}

void Selection::add(const std::weak_ptr<Product>& product){
    if (size_ >= capacity_) {resize(); }
    dynamicProductList_[size_] = product;
    ++size_;
}

void Selection::print() const {
    for (std::size_t i = 0; i < size_; ++i) {
        auto product = dynamicProductList_[i].lock();

        if (product) {
            std::cout << "Название: " << product->getName() << '\n';
            std::cout << "Категория: " << product->getCategory() << '\n';
            std::cout << "Цена: " << product->getCost() << '\n';
        } else {
            std::cout << "[Товар удалён]\n";
        }
    }
}