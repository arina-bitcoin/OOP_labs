#include "services/BookCommandService.hpp"

#include <memory>
#include <stdexcept>
#include <utility>
#include <vector>

namespace bookstore::services {

BookCommandService::BookCommandService(repositories::IBookRepository& bookRepository,
    const factories::IBookFactory& bookFactory,
    const repositories::IAuthorReader& authorRepository,
    const repositories::IOrderReader& orderRepository)
    : bookRepository_(bookRepository),
      bookFactory_(bookFactory),
      authorRepository_(authorRepository),
      enricher_(authorRepository),
      orderRepository_(orderRepository) {}

void BookCommandService::ensureAuthorExists(int authorId) const {
    if (!authorRepository_.findById(authorId).has_value()) {
        throw std::invalid_argument("Author does not exist: " + std::to_string(authorId));
    }
}

void BookCommandService::addBook(const std::string& type, const common::Attributes& attributes) {
    ensureAuthorExists(attributes.getInt(models::Book::kAuthorIdKey));
    auto book = bookFactory_.create(type, attributes);
    bookRepository_.add(std::move(book));
}

bool BookCommandService::updateBook(const std::string& type, const common::Attributes& attributes) {
    const auto existing = bookRepository_.findById(attributes.getInt(models::Book::kIdKey));

    if (!existing.has_value()) {
        return false;
    }

    if (existing->bookType != type) {
        throw std::invalid_argument("Book type cannot be changed on update");
    }

    ensureAuthorExists(attributes.getInt(models::Book::kAuthorIdKey));
    auto book = bookFactory_.create(type, attributes);
    return bookRepository_.update(std::move(book));
}

bool BookCommandService::removeBook(int id) {
    if (!orderRepository_.findByBookId(id).empty()) {
        throw std::domain_error("Cannot remove book with existing orders");
    }

    return bookRepository_.remove(id);
}

std::size_t BookCommandService::removeBooksByCriteria(const criteria::IBookCriteria& criterion) {
    auto books = bookRepository_.findAll();

    std::vector<int> idsToRemove;
    for (auto& raw : books) {
        const auto book = enricher_.enrich(std::move(raw));
        if (criterion.matches(book)) {
            if (!orderRepository_.findByBookId(book.id).empty()) {
                throw std::domain_error("Cannot remove book with existing orders");
            }
            idsToRemove.push_back(book.id);
        }
    }

    for (const int id : idsToRemove) {
        bookRepository_.remove(id);
    }

    return idsToRemove.size();
}

}
