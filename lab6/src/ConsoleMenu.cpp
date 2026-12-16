#include "ui/ConsoleMenu.hpp"

#include <exception>
#include <iostream>

#include "ui/MenuErrorHandler.hpp"

namespace bookstore::ui {

ConsoleMenu::ConsoleMenu(BooksMenu& booksMenu, AuthorsMenu& authorsMenu, OrdersMenu& ordersMenu)
    : booksMenu_(booksMenu), authorsMenu_(authorsMenu), ordersMenu_(ordersMenu) {}

void ConsoleMenu::run() {
    while (true) {
        std::cout << "\nBOOK STORE\n"
                  << "1. Books\n"
                  << "2. Authors\n"
                  << "3. Orders\n"
                  << "0. Exit\n";

        try {
            const int choice = input_.readInt("Choose: ");

            switch (choice) {
                case 1:
                    booksMenu_.run();
                    break;
                case 2:
                    authorsMenu_.run();
                    break;
                case 3:
                    ordersMenu_.run();
                    break;
                case 0:
                    std::cout << "Goodbye!\n";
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
