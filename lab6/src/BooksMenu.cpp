#include "ui/BooksMenu.hpp"

#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

#include "ui/MenuErrorHandler.hpp"

namespace bookstore::ui {

BooksMenu::BooksMenu(services::IBookCommandService& bookCommands,
    services::IBookQueryService& bookQueries,
    const factories::IBookTypeCatalog& bookTypes,
    const IBookPrinter& bookPrinter,
    const CriteriaPrompter& criteriaPrompter)
    : bookCommands_(bookCommands),
      bookQueries_(bookQueries),
      bookTypes_(bookTypes),
      bookPrinter_(bookPrinter),
      criteriaPrompter_(criteriaPrompter) {}

void BooksMenu::printBooks(const std::vector<models::BookInfo>& books) const {
    if (books.empty()) {
        std::cout << "No books found.\n";
        return;
    }

    for (const auto& book : books) {
        std::cout << bookPrinter_.format(book) << '\n';
    }
}

std::string BooksMenu::readBookType() const {
    const auto types = bookTypes_.registeredTypes();
    std::cout << "Available book types: ";
    for (const auto& type : types) {
        std::cout << type << ' ';
    }
    std::cout << '\n';

    return input_.readString("Book type: ");
}

void BooksMenu::showBookById() const {
    const int id = input_.readInt("Book ID: ");
    const auto book = bookQueries_.getBookById(id);

    if (!book.has_value()) {
        std::cout << "Book not found\n";
        return;
    }

    std::cout << bookPrinter_.format(*book) << '\n';
}

void BooksMenu::addBook() {
    const std::string type = readBookType();
    const auto attributes = input_.readAttributes(bookTypes_.fieldsFor(type));

    bookCommands_.addBook(type, attributes);
    std::cout << "Book added successfully.\n";
}

void BooksMenu::updateBook() {
    const std::string type = readBookType();
    const auto attributes = input_.readAttributes(bookTypes_.fieldsFor(type));

    if (bookCommands_.updateBook(type, attributes)) {
        std::cout << "Book updated successfully.\n";
    } else {
        std::cout << "Book not found\n";
    }
}

void BooksMenu::removeBook() {
    const int id = input_.readInt("Book ID to remove: ");

    if (bookCommands_.removeBook(id)) {
        std::cout << "Book removed successfully\n";
    } else {
        std::cout << "Book not found\n";
    }
}

void BooksMenu::searchBooks() {
    const auto criterion = criteriaPrompter_.prompt();
    printBooks(bookQueries_.findBooks(*criterion));
}

void BooksMenu::countBooks() const {
    const auto criterion = criteriaPrompter_.prompt();
    std::cout << "Matching books: " << bookQueries_.countBooks(*criterion) << '\n';
}

void BooksMenu::removeBooksByCriteria() {
    const auto criterion = criteriaPrompter_.prompt();
    const std::size_t removed = bookCommands_.removeBooksByCriteria(*criterion);
    std::cout << "Removed books: " << removed << '\n';
}

std::string BooksMenu::readMetricKey() const {
    const auto metrics = bookQueries_.metricKeys();
    std::cout << "Available metrics: ";
    for (const auto& metric : metrics) {
        std::cout << metric << ' ';
    }
    std::cout << '\n';

    return input_.readString("Metric: ");
}

void BooksMenu::showBookStatistics() const {
    std::cout << "Total books: " << bookQueries_.getAllBooks().size() << '\n';

    const std::string metric = readMetricKey();
    std::cout << "Total " << metric << ": " << bookQueries_.calculateTotal(metric) << '\n'
              << "Average " << metric << ": " << bookQueries_.calculateAverage(metric) << '\n';
}

void BooksMenu::showTopBooks() const {
    const std::string metric = readMetricKey();
    const int count = input_.readInt("Number of books: ");

    if (count < 0) {
        std::cout << "Number cannot be negative\n";
        return;
    }

    printBooks(bookQueries_.getTopN(metric, static_cast<std::size_t>(count)));
}

void BooksMenu::run() {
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
            if (reportMenuError(exception)) {
                return;
            }
        }
    }
}

}
