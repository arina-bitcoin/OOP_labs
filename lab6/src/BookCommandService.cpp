#include "services/BookCommandService.hpp"

#include <memory>
#include <utility>
#include <vector>

namespace bookstore::services {

BookCommandService::BookCommandService(repositories::IBookRepository& bookRepository,
    factories::BookRegistry& bookRegistry,
    factories::CriteriaRegistry& criteriaRegistry)
    : bookRepository_(bookRepository), bookRegistry_(bookRegistry), criteriaRegistry_(criteriaRegistry) {}

void BookCommandService::addBook(const std::string& type, const factories::BookData& data) {
    auto book = bookRegistry_.create(type, data);
    bookRepository_.add(std::move(book));
}

bool BookCommandService::updateBook(const std::string& type, const factories::BookData& data) {
    auto book = bookRegistry_.create(type, data);
    return bookRepository_.update(std::move(book));
}

bool BookCommandService::removeBook(int id) {
    return bookRepository_.remove(id);
}

std::size_t BookCommandService::removeBooksByCriteria(const std::string& criterionType, const std::string& value) {
    auto criterion = criteriaRegistry_.create(criterionType, value);
    const auto books = bookRepository_.findAll();

    std::vector<int> idsToRemove;
    for (const auto* book : books) {
        if (criterion->matches(*book)) {
            idsToRemove.push_back(book->getId());
        }
    }

    std::size_t removedCount = 0;
    for (const int id : idsToRemove) {
        if (bookRepository_.remove(id)) {
            ++removedCount;
        }
    }

    return removedCount;
}

}
