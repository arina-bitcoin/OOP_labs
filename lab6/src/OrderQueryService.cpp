#include "services/OrderQueryService.hpp"

namespace bookstore::services {

OrderQueryService::OrderQueryService(const repositories::IOrderReader& orderRepository)
    : orderRepository_(orderRepository) {}

std::optional<models::Order> OrderQueryService::getOrderById(int id) const {
    return orderRepository_.findById(id);
}

std::vector<models::Order> OrderQueryService::getAllOrders() const {
    return orderRepository_.findAll();
}

std::vector<models::Order> OrderQueryService::getOrdersByBookId(int bookId) const {
    return orderRepository_.findByBookId(bookId);
}

}
