#pragma once 

#include <cstdint>
#include <cstddef>
#include <string>
#include <utility>

class Product {
private:
    std::string category_;
    std::string name_;
    std::int64_t cost_;

    inline static std::size_t alive_ = 0;

public:
    Product(std::string category, std::string name, std::int64_t cost)
        : category_(std::move(category)),
          name_(std::move(name)),
          cost_(cost) {
        ++alive_;
    }

    Product(const Product& other)
        : category_(other.category_),
          name_(other.name_),
          cost_(other.cost_) {
        ++alive_;
    }

    Product(Product&& other) noexcept
        : category_(std::move(other.category_)),
          name_(std::move(other.name_)),
          cost_(other.cost_) {
        ++alive_;
    }

    Product& operator=(const Product&) = default;
    Product& operator=(Product&&) noexcept = default;

    ~Product() { --alive_; }

    const std::string& getCategory() const { return category_; }
    const std::string& getName() const { return name_; }
    std::int64_t getCost() const { return cost_; }
    static std::size_t getAlive() { return alive_; }

    bool operator==(const Product& other) const {
        return cost_ == other.cost_;
    }

    bool operator<(const Product& other) const {
        return cost_ < other.cost_;
    }
};
