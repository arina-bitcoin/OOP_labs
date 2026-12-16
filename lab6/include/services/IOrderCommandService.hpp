#pragma once

namespace bookstore::services {

class IOrderCommandService {
public:
    virtual ~IOrderCommandService() = default;

    virtual void addOrder(int id, int bookId, int quantity) = 0;
    virtual bool updateOrderQuantity(int id, int quantity) = 0;
    virtual bool removeOrder(int id) = 0;
};

}
