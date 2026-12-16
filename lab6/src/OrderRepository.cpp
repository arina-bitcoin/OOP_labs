#include "repositories/OrderRepository.hpp"

#include <algorithm>
#include <stdexcept>
#include <vector>

namespace bookstore::repositories {

void OrderRepository::add(const models::Order& order) {
    const auto existing = findById(order.getId());

    if (existing.has_value()) {
        throw std::invalid_argument("Order already exists");
    }

    orders_.push_back(order);
}

std::optional<models::Order> OrderRepository::findById(int id) const {
    const auto it =
        std::find_if(orders_.begin(), orders_.end(), [id](const models::Order& order) { return order.getId() == id; });

    if (it == orders_.end()) {
        return std::nullopt;
    }

    return *it;
}

std::vector<models::Order> OrderRepository::findAll() const {
    return orders_;
}

bool OrderRepository::update(const models::Order& order) {
    const auto it = std::find_if(orders_.begin(), orders_.end(), [&order](const models::Order& current) {
        return current.getId() == order.getId();
    });

    if (it == orders_.end()) {
        return false;
    }

    *it = order;
    return true;
}

bool OrderRepository::remove(int id) {
    const auto oldSize = orders_.size();

    std::erase_if(orders_, [id](const models::Order& order) { return order.getId() == id; });

    return orders_.size() != oldSize;
}

}
