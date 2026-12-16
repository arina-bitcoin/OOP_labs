#pragma once

#include "ui/AuthorsMenu.hpp"
#include "ui/BooksMenu.hpp"
#include "ui/ConsoleInput.hpp"
#include "ui/OrdersMenu.hpp"

namespace bookstore::ui {

class ConsoleMenu {
private:
    BooksMenu& booksMenu_;
    AuthorsMenu& authorsMenu_;
    OrdersMenu& ordersMenu_;
    ConsoleInput input_;

public:
    ConsoleMenu(BooksMenu& booksMenu, AuthorsMenu& authorsMenu, OrdersMenu& ordersMenu);

    void run();
};

}
