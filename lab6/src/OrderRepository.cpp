#include "repositories/OrderRepository.hpp"

#include <algorithm>
#include <iterator>
#include <stdexcept>

namespace bookstore::repositories {

void OrderRepository::add(const models::Order& order) {
    const bool inserted = orders_.emplace(order.getId(), order).second;

    if (!inserted) {
        throw std::invalid_argument("Order already exists");
    }
}

std::optional<models::Order> OrderRepository::findById(int id) const {
    const auto it = orders_.find(id);

    if (it == orders_.end()) {
        return std::nullopt;
    }

    return it->second;
}

std::vector<models::Order> OrderRepository::findAll() const {
    std::vector<models::Order> result;
    result.reserve(orders_.size());

    std::transform(
        orders_.begin(), orders_.end(), std::back_inserter(result), [](const auto& entry) { return entry.second; });

    return result;
}

std::vector<models::Order> OrderRepository::findByBookId(int bookId) const {
    std::vector<models::Order> result;

    for (const auto& entry : orders_) {
        if (entry.second.getBookId() == bookId) {
            result.push_back(entry.second);
        }
    }

    return result;
}

bool OrderRepository::update(const models::Order& order) {
    const auto it = orders_.find(order.getId());

    if (it == orders_.end()) {
        return false;
    }

    it->second = order;
    return true;
}

bool OrderRepository::remove(int id) {
    return orders_.erase(id) > 0;
}

}
