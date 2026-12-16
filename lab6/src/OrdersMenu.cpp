#include "ui/OrdersMenu.hpp"

#include <iostream>

#include "ui/MenuErrorHandler.hpp"

namespace bookstore::ui {

OrdersMenu::OrdersMenu(services::IOrderCommandService& orderCommands, services::IOrderQueryService& orderQueries)
    : orderCommands_(orderCommands), orderQueries_(orderQueries) {}

void OrdersMenu::showAllOrders() const {
    for (const auto& order : orderQueries_.getAllOrders()) {
        std::cout << "ID: " << order.getId() << " | Book ID: " << order.getBookId()
                  << " | Quantity: " << order.getQuantity() << " | Total: " << order.getTotalPrice() << '\n';
    }
}

void OrdersMenu::showOrderById() const {
    const int id = input_.readInt("Order ID: ");
    const auto order = orderQueries_.getOrderById(id);

    if (!order.has_value()) {
        std::cout << "Order not found\n";
        return;
    }

    std::cout << "ID: " << order->getId() << '\n'
              << "Book ID: " << order->getBookId() << '\n'
              << "Quantity: " << order->getQuantity() << '\n'
              << "Unit price: " << order->getUnitPrice() << '\n'
              << "Total price: " << order->getTotalPrice() << '\n';
}

void OrdersMenu::addOrder() {
    const int id = input_.readInt("Order ID: ");
    const int bookId = input_.readInt("Book ID: ");
    const int quantity = input_.readInt("Quantity: ");

    orderCommands_.addOrder(id, bookId, quantity);
    std::cout << "Order added successfully.\n";
}

void OrdersMenu::updateOrderQuantity() {
    const int id = input_.readInt("Order ID to update: ");
    const int quantity = input_.readInt("New quantity: ");

    if (orderCommands_.updateOrderQuantity(id, quantity)) {
        std::cout << "Order updated successfully.\n";
    } else {
        std::cout << "Order not found\n";
    }
}

void OrdersMenu::removeOrder() {
    const int id = input_.readInt("Order ID to remove: ");

    if (orderCommands_.removeOrder(id)) {
        std::cout << "Order removed successfully\n";
    } else {
        std::cout << "Order not found\n";
    }
}

void OrdersMenu::run() {
    while (true) {
        std::cout << "\nORDERS\n"
                  << "1. Show all orders\n"
                  << "2. Show order by ID\n"
                  << "3. Add order\n"
                  << "4. Update order quantity\n"
                  << "5. Remove order\n"
                  << "0. Back\n";

        try {
            const int choice = input_.readInt("Choose: ");

            switch (choice) {
                case 1:
                    showAllOrders();
                    break;
                case 2:
                    showOrderById();
                    break;
                case 3:
                    addOrder();
                    break;
                case 4:
                    updateOrderQuantity();
                    break;
                case 5:
                    removeOrder();
                    break;
                case 0:
                    return;
                default:
                    std::cout << "Unknown menu option\n";
            }
        } catch (const std::exception& exception) {
            if (reportMenuError(exception)) {
                return;
            }
        }
    }
}

}
