#pragma once

#include "repositories/IBookReader.hpp"
#include "repositories/IOrderRepository.hpp"
#include "services/IOrderCommandService.hpp"

namespace bookstore::services {

class OrderCommandService : public IOrderCommandService {
private:
    repositories::IOrderRepository& orderRepository_;
    const repositories::IBookReader& bookRepository_;

public:
    OrderCommandService(
        repositories::IOrderRepository& orderRepository, const repositories::IBookReader& bookRepository);

    void addOrder(int id, int bookId, int quantity) override;
    bool updateOrderQuantity(int id, int quantity) override;
    bool removeOrder(int id) override;
};

}
