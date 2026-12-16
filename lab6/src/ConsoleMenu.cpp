#include "ui/ConsoleMenu.hpp"

#include <cstddef>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
#include <vector>

#include "factories/BookRegistry.hpp"

namespace bookstore::ui {
namespace {

void printBooks(const std::vector<const models::Book*>& books) {
    for (const auto* book : books) {
        book->displayInfo();
        std::cout << '\n';
    }
}

}

ConsoleMenu::ConsoleMenu(services::BookCommandService& commandService, services::BookQueryService& queryService)
    : commandService_(commandService), queryService_(queryService) {}

int ConsoleMenu::readInt(const std::string& message) const {
    int value{};

    while (true) {
        std::cout << message;

        if (std::cin >> value) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }

        if (std::cin.eof()) {
            throw std::runtime_error("Unexpected end of input");
        }

        std::cout << "Invalid input. Try again.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

double ConsoleMenu::readDouble(const std::string& message) const {
    double value{};

    while (true) {
        std::cout << message;

        if (std::cin >> value) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            if (value >= 0.0) {
                return value;
            }
        } else {
            if (std::cin.eof()) {
                throw std::runtime_error("Unexpected end of input");
            }

            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }

        std::cout << "Invalid input. Try again.\n";
    }
}

std::string ConsoleMenu::readString(const std::string& message) const {
    std::cout << message;

    std::string value;
    if (!std::getline(std::cin, value)) {
        throw std::runtime_error("Unexpected end of input");
    }

    return value;
}

void ConsoleMenu::showBooks() const {
    const auto books = queryService_.getAllBooks();

    if (books.empty()) {
        std::cout << "No books found.\n";
        return;
    }

    printBooks(books);
}

void ConsoleMenu::addBook() {
    factories::BookData data{};

    data.id = readInt("Book ID: ");
    data.isbn = readString("ISBN: ");
    data.title = readString("Title: ");
    data.authorId = readInt("Author ID: ");
    data.price = readDouble("Price: ");

    const std::string type = readString("Book type (paper/electronic): ");

    if (type == "paper") {
        data.pageCount = readInt("Page count: ");
        data.coverType = readString("Cover type: ");
    } else if (type == "electronic") {
        data.fileFormat = readString("File format: ");
        data.fileSizeMb = readDouble("File size (MB): ");
    }

    commandService_.addBook(type, data);

    std::cout << "Book added successfully.\n";
}

void ConsoleMenu::removeBook() {
    const int id = readInt("Book ID to remove: ");

    if (commandService_.removeBook(id)) {
        std::cout << "Book removed successfully\n";
    } else {
        std::cout << "Book not found\n";
    }
}

void ConsoleMenu::searchBooks() {
    const std::string type = readString("Search by (isbn/title): ");
    const std::string value = readString("Search value: ");

    const auto books = queryService_.findBooks(type, value);

    if (books.empty()) {
        std::cout << "No matching books found\n";
        return;
    }

    printBooks(books);
}

void ConsoleMenu::showStatistics() const {
    std::cout << "Total books: " << queryService_.getAllBooks().size() << '\n'
              << "Total price: " << queryService_.calculateTotalPrice() << '\n'
              << "Average price: " << queryService_.calculateAveragePrice() << '\n';
}

void ConsoleMenu::showTopBooks() const {
    const int count = readInt("Number of books: ");

    if (count < 0) {
        std::cout << "Number cannot be negative\n";
        return;
    }

    const auto books = queryService_.getTopNByPrice(static_cast<std::size_t>(count));

    if (books.empty()) {
        std::cout << "No books found.\n";
        return;
    }

    printBooks(books);
}

void ConsoleMenu::run() {
    while (true) {
        std::cout << "\nBOOK STORE\n"
                  << "1. Show all books\n"
                  << "2. Add book\n"
                  << "3. Remove book\n"
                  << "4. Search books\n"
                  << "5. Show statistics\n"
                  << "6. Show top books\n"
                  << "0. Exit\n";

        try {
            const int choice = readInt("Choose: ");

            switch (choice) {
                case 1:
                    showBooks();
                    break;

                case 2:
                    addBook();
                    break;

                case 3:
                    removeBook();
                    break;

                case 4:
                    searchBooks();
                    break;

                case 5:
                    showStatistics();
                    break;

                case 6:
                    showTopBooks();
                    break;

                case 0:
                    std::cout << "Goodbye!\n";
                    return;

                default:
                    std::cout << "Unknown menu option\n";
            }
        } catch (const std::exception& exception) {
            std::cout << "Error: " << exception.what() << '\n';

            if (std::cin.eof()) {
                return;
            }
        }
    }
}

}
