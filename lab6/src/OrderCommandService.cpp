#include "services/OrderCommandService.hpp"

#include <stdexcept>

namespace bookstore::services {

OrderCommandService::OrderCommandService(
    repositories::IOrderRepository& orderRepository, const repositories::IBookReader& bookRepository)
    : orderRepository_(orderRepository), bookRepository_(bookRepository) {}

void OrderCommandService::addOrder(int id, int bookId, int quantity) {
    const auto book = bookRepository_.findById(bookId);

    if (!book.has_value()) {
        throw std::invalid_argument("Book does not exist: " + std::to_string(bookId));
    }

    orderRepository_.add(models::Order(id, bookId, quantity, book->price));
}

bool OrderCommandService::updateOrderQuantity(int id, int quantity) {
    const auto existing = orderRepository_.findById(id);

    if (!existing.has_value()) {
        return false;
    }

    models::Order updated = *existing;
    updated.setQuantity(quantity);
    return orderRepository_.update(updated);
}

bool OrderCommandService::removeOrder(int id) {
    return orderRepository_.remove(id);
}

}
