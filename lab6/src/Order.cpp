#include "models/Order.hpp"

#include <cmath>
#include <stdexcept>

namespace bookstore::models {

Order::Order(int id, int bookId, int quantity, double unitPrice)
    : id_(id), bookId_(bookId), quantity_(quantity), unitPrice_(unitPrice) {
    if (id_ < 0) {
        throw std::invalid_argument("Order ID cannot be negative");
    }

    if (bookId_ < 0) {
        throw std::invalid_argument("Book ID cannot be negative");
    }

    if (quantity_ <= 0) {
        throw std::invalid_argument("Quantity must be positive");
    }

    if (!std::isfinite(unitPrice_) || unitPrice_ < 0.0) {
        throw std::invalid_argument("Unit price must be a non-negative finite number");
    }
}

int Order::getId() const noexcept {
    return id_;
}

int Order::getBookId() const noexcept {
    return bookId_;
}

int Order::getQuantity() const noexcept {
    return quantity_;
}

double Order::getUnitPrice() const noexcept {
    return unitPrice_;
}

double Order::getTotalPrice() const noexcept {
    return quantity_ * unitPrice_;
}

void Order::setQuantity(int quantity) {
    if (quantity <= 0) {
        throw std::invalid_argument("Quantity must be positive");
    }

    quantity_ = quantity;
}

}
