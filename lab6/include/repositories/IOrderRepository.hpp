#pragma once

#include "models/Order.hpp"

#include <optional>
#include <vector>

namespace bookstore::repositories {

class IOrderRepository {
public:
    virtual ~IOrderRepository() = default;

    virtual void add(const models::Order& order) = 0;
    virtual std::optional<models::Order> findById(int id) const = 0;
    virtual std::vector<models::Order> findAll() const = 0;
    virtual bool update(const models::Order& order) = 0;
    virtual bool remove(int id) = 0;
};

}
