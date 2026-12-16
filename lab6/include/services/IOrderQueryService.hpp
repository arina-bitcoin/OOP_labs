#pragma once

#include "models/Order.hpp"

#include <optional>
#include <vector>

namespace bookstore::services {

class IOrderQueryService {
public:
    virtual ~IOrderQueryService() = default;

    virtual std::optional<models::Order> getOrderById(int id) const = 0;
    virtual std::vector<models::Order> getAllOrders() const = 0;
    virtual std::vector<models::Order> getOrdersByBookId(int bookId) const = 0;
};

}
