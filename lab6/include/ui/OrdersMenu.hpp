#pragma once

#include "services/IOrderCommandService.hpp"
#include "services/IOrderQueryService.hpp"
#include "ui/ConsoleInput.hpp"

namespace bookstore::ui {

class OrdersMenu {
private:
    services::IOrderCommandService& orderCommands_;
    services::IOrderQueryService& orderQueries_;
    ConsoleInput input_;

    void showAllOrders() const;
    void showOrderById() const;
    void addOrder();
    void updateOrderQuantity();
    void removeOrder();

public:
    OrdersMenu(services::IOrderCommandService& orderCommands, services::IOrderQueryService& orderQueries);

    void run();
};

}
