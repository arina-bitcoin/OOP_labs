#include "ui/ConsoleMenu.hpp"

#include <cstddef>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

#include "criteria/CompositeCriteria.hpp"

namespace bookstore::ui {

ConsoleMenu::ConsoleMenu(services::IBookCommandService& bookCommands,
    services::IBookQueryService& bookQueries,
    services::IAuthorCommandService& authorCommands,
    services::IAuthorQueryService& authorQueries,
    services::IOrderCommandService& orderCommands,
    services::IOrderQueryService& orderQueries,
    const factories::IBookFactory& bookFactory,
    const factories::ICriteriaFactory& criteriaFactory,
    const IBookPrinter& bookPrinter)
    : bookCommands_(bookCommands),
      bookQueries_(bookQueries),
      authorCommands_(authorCommands),
      authorQueries_(authorQueries),
      orderCommands_(orderCommands),
      orderQueries_(orderQueries),
      bookFactory_(bookFactory),
      criteriaFactory_(criteriaFactory),
      bookPrinter_(bookPrinter) {}

void ConsoleMenu::printBooks(const std::vector<models::BookInfo>& books) const {
    if (books.empty()) {
        std::cout << "No books found.\n";
        return;
    }

    for (const auto& book : books) {
        std::cout << bookPrinter_.format(book) << '\n';
    }
}

std::unique_ptr<criteria::IBookCriteria> ConsoleMenu::promptLeafCriteria() const {
    const auto keys = criteriaFactory_.registeredKeys();
    std::cout << "Available criteria: ";
    for (const auto& key : keys) {
        std::cout << key << ' ';
    }
    std::cout << '\n';

    const std::string key = input_.readString("Criterion: ");
    const auto params = input_.readAttributes(criteriaFactory_.fieldsFor(key));
    return criteriaFactory_.create(key, params);
}

std::unique_ptr<criteria::IBookCriteria> ConsoleMenu::promptCriteria() const {
    const std::string mode = input_.readString("Criteria mode (single/and/or/not): ");

    if (mode == "single") {
        return promptLeafCriteria();
    }

    if (mode == "not") {
        return std::make_unique<criteria::NotCriteria>(promptCriteria());
    }

    if (mode == "and" || mode == "or") {
        const int count = input_.readInt("Number of criteria: ");
        if (count <= 0) {
            throw std::invalid_argument("Number of criteria must be positive");
        }

        std::vector<std::unique_ptr<criteria::IBookCriteria>> children;
        children.reserve(static_cast<std::size_t>(count));

        for (int i = 0; i < count; ++i) {
            children.push_back(promptCriteria());
        }

        if (mode == "and") {
            return std::make_unique<criteria::AndCriteria>(std::move(children));
        }
        return std::make_unique<criteria::OrCriteria>(std::move(children));
    }

    throw std::invalid_argument("Unknown criteria mode: " + mode);
}

bool ConsoleMenu::handleError(const std::exception& exception) const {
    std::cout << "Error: " << exception.what() << '\n';
    return std::cin.eof();
}

void ConsoleMenu::showBookById() const {
    const int id = input_.readInt("Book ID: ");
    const auto book = bookQueries_.getBookById(id);

    if (!book.has_value()) {
        std::cout << "Book not found\n";
        return;
    }

    std::cout << bookPrinter_.format(*book) << '\n';
}

void ConsoleMenu::addBook() {
    const auto types = bookFactory_.registeredTypes();
    std::cout << "Available book types: ";
    for (const auto& type : types) {
        std::cout << type << ' ';
    }
    std::cout << '\n';

    const std::string type = input_.readString("Book type: ");
    const auto attributes = input_.readAttributes(bookFactory_.fieldsFor(type));

    bookCommands_.addBook(type, attributes);
    std::cout << "Book added successfully.\n";
}

void ConsoleMenu::updateBook() {
    const int id = input_.readInt("Book ID to update: ");
    const auto types = bookFactory_.registeredTypes();
    std::cout << "Available book types: ";
    for (const auto& type : types) {
        std::cout << type << ' ';
    }
    std::cout << '\n';

    const std::string type = input_.readString("Book type: ");
    const auto attributes = input_.readAttributes(bookFactory_.fieldsFor(type));

    if (bookCommands_.updateBook(id, type, attributes)) {
        std::cout << "Book updated successfully.\n";
    } else {
        std::cout << "Book not found\n";
    }
}

void ConsoleMenu::removeBook() {
    const int id = input_.readInt("Book ID to remove: ");

    if (bookCommands_.removeBook(id)) {
        std::cout << "Book removed successfully\n";
    } else {
        std::cout << "Book not found\n";
    }
}

void ConsoleMenu::searchBooks() {
    const auto criterion = promptCriteria();
    printBooks(bookQueries_.findBooks(*criterion));
}

void ConsoleMenu::countBooks() const {
    const auto criterion = promptCriteria();
    std::cout << "Matching books: " << bookQueries_.countBooks(*criterion) << '\n';
}

void ConsoleMenu::removeBooksByCriteria() {
    const auto criterion = promptCriteria();
    const std::size_t removed = bookCommands_.removeBooksByCriteria(*criterion);
    std::cout << "Removed books: " << removed << '\n';
}

void ConsoleMenu::showBookStatistics() const {
    std::cout << "Total books: " << bookQueries_.getAllBooks().size() << '\n'
              << "Total price: " << bookQueries_.calculateTotalPrice() << '\n'
              << "Average price: " << bookQueries_.calculateAveragePrice() << '\n';
}

void ConsoleMenu::showTopBooks() const {
    const auto metrics = bookQueries_.metricKeys();
    std::cout << "Available metrics: ";
    for (const auto& metric : metrics) {
        std::cout << metric << ' ';
    }
    std::cout << '\n';

    const std::string metric = input_.readString("Metric: ");
    const int count = input_.readInt("Number of books: ");

    if (count < 0) {
        std::cout << "Number cannot be negative\n";
        return;
    }

    printBooks(bookQueries_.getTopN(metric, static_cast<std::size_t>(count)));
}

void ConsoleMenu::booksMenu() {
    while (true) {
        std::cout << "\nBOOKS\n"
                  << "1. Show all books\n"
                  << "2. Show book by ID\n"
                  << "3. Add book\n"
                  << "4. Update book\n"
                  << "5. Remove book by ID\n"
                  << "6. Search books\n"
                  << "7. Count books by criteria\n"
                  << "8. Remove books by criteria\n"
                  << "9. Show statistics\n"
                  << "10. Show top books\n"
                  << "0. Back\n";

        try {
            const int choice = input_.readInt("Choose: ");

            switch (choice) {
                case 1:
                    printBooks(bookQueries_.getAllBooks());
                    break;
                case 2:
                    showBookById();
                    break;
                case 3:
                    addBook();
                    break;
                case 4:
                    updateBook();
                    break;
                case 5:
                    removeBook();
                    break;
                case 6:
                    searchBooks();
                    break;
                case 7:
                    countBooks();
                    break;
                case 8:
                    removeBooksByCriteria();
                    break;
                case 9:
                    showBookStatistics();
                    break;
                case 10:
                    showTopBooks();
                    break;
                case 0:
                    return;
                default:
                    std::cout << "Unknown menu option\n";
            }
        } catch (const std::exception& exception) {
            if (handleError(exception)) {
                return;
            }
        }
    }
}

void ConsoleMenu::showAuthorById() const {
    const int id = input_.readInt("Author ID: ");
    const auto author = authorQueries_.getAuthorById(id);

    if (!author.has_value()) {
        std::cout << "Author not found\n";
        return;
    }

    std::cout << "ID: " << author->getId() << '\n'
              << "Name: " << author->getFullName() << '\n'
              << "Country: " << author->getCountry() << '\n';
}

void ConsoleMenu::addAuthor() {
    const int id = input_.readInt("Author ID: ");
    const std::string firstName = input_.readString("First name: ");
    const std::string lastName = input_.readString("Last name: ");
    const std::string country = input_.readString("Country: ");

    authorCommands_.addAuthor(models::Author(id, firstName, lastName, country));
    std::cout << "Author added successfully.\n";
}

void ConsoleMenu::updateAuthor() {
    const int id = input_.readInt("Author ID to update: ");
    const std::string firstName = input_.readString("First name: ");
    const std::string lastName = input_.readString("Last name: ");
    const std::string country = input_.readString("Country: ");

    if (authorCommands_.updateAuthor(models::Author(id, firstName, lastName, country))) {
        std::cout << "Author updated successfully.\n";
    } else {
        std::cout << "Author not found\n";
    }
}

void ConsoleMenu::removeAuthor() {
    const int id = input_.readInt("Author ID to remove: ");

    if (authorCommands_.removeAuthor(id)) {
        std::cout << "Author removed successfully\n";
    } else {
        std::cout << "Author not found\n";
    }
}

void ConsoleMenu::authorsMenu() {
    while (true) {
        std::cout << "\nAUTHORS\n"
                  << "1. Show all authors\n"
                  << "2. Show author by ID\n"
                  << "3. Add author\n"
                  << "4. Update author\n"
                  << "5. Remove author\n"
                  << "0. Back\n";

        try {
            const int choice = input_.readInt("Choose: ");

            switch (choice) {
                case 1:
                    for (const auto& author : authorQueries_.getAllAuthors()) {
                        std::cout << "ID: " << author.getId() << " | " << author.getFullName() << " | "
                                  << author.getCountry() << '\n';
                    }
                    break;
                case 2:
                    showAuthorById();
                    break;
                case 3:
                    addAuthor();
                    break;
                case 4:
                    updateAuthor();
                    break;
                case 5:
                    removeAuthor();
                    break;
                case 0:
                    return;
                default:
                    std::cout << "Unknown menu option\n";
            }
        } catch (const std::exception& exception) {
            if (handleError(exception)) {
                return;
            }
        }
    }
}

void ConsoleMenu::showOrderById() const {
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

void ConsoleMenu::addOrder() {
    const int id = input_.readInt("Order ID: ");
    const int bookId = input_.readInt("Book ID: ");
    const int quantity = input_.readInt("Quantity: ");

    orderCommands_.addOrder(id, bookId, quantity);
    std::cout << "Order added successfully.\n";
}

void ConsoleMenu::updateOrderQuantity() {
    const int id = input_.readInt("Order ID to update: ");
    const int quantity = input_.readInt("New quantity: ");

    if (orderCommands_.updateOrderQuantity(id, quantity)) {
        std::cout << "Order updated successfully.\n";
    } else {
        std::cout << "Order not found\n";
    }
}

void ConsoleMenu::removeOrder() {
    const int id = input_.readInt("Order ID to remove: ");

    if (orderCommands_.removeOrder(id)) {
        std::cout << "Order removed successfully\n";
    } else {
        std::cout << "Order not found\n";
    }
}

void ConsoleMenu::ordersMenu() {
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
                    for (const auto& order : orderQueries_.getAllOrders()) {
                        std::cout << "ID: " << order.getId() << " | Book ID: " << order.getBookId()
                                  << " | Quantity: " << order.getQuantity() << " | Total: " << order.getTotalPrice()
                                  << '\n';
                    }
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
            if (handleError(exception)) {
                return;
            }
        }
    }
}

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
                    booksMenu();
                    break;
                case 2:
                    authorsMenu();
                    break;
                case 3:
                    ordersMenu();
                    break;
                case 0:
                    std::cout << "Goodbye!\n";
                    return;
                default:
                    std::cout << "Unknown menu option\n";
            }
        } catch (const std::exception& exception) {
            if (handleError(exception)) {
                return;
            }
        }
    }
}

}
