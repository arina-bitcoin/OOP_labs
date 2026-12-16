#pragma once

#include "models/Order.hpp"
#include "repositories/IOrderReader.hpp"
#include "services/IOrderQueryService.hpp"

#include <optional>
#include <vector>

namespace bookstore::services {

class OrderQueryService : public IOrderQueryService {
private:
    const repositories::IOrderReader& orderRepository_;

public:
    explicit OrderQueryService(const repositories::IOrderReader& orderRepository);

    std::optional<models::Order> getOrderById(int id) const override;
    std::vector<models::Order> getAllOrders() const override;
    std::vector<models::Order> getOrdersByBookId(int bookId) const override;
};

}
