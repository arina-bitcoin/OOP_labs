#include "repositories/BookRepository.hpp"

#include <stdexcept>
#include <utility>

namespace bookstore::repositories {

models::BookInfo BookRepository::toInfo(const models::Book& book) {
    models::BookInfo info;
    info.id = book.getId();
    info.isbn = book.getIsbn();
    info.title = book.getTitle();
    info.authorId = book.getAuthorId();
    info.bookType = book.getBookType();
    info.price = book.getPrice();
    info.attributes = book.attributes();
    return info;
}

void BookRepository::add(std::unique_ptr<models::Book> book) {
    if (!book) {
        throw std::invalid_argument("Book cannot be null");
    }

    const int id = book->getId();
    const bool inserted = books_.emplace(id, std::move(book)).second;

    if (!inserted) {
        throw std::invalid_argument("Book already exists");
    }
}

std::optional<models::BookInfo> BookRepository::findById(int id) const {
    const auto it = books_.find(id);

    if (it == books_.end()) {
        return std::nullopt;
    }

    return toInfo(*it->second);
}

std::vector<models::BookInfo> BookRepository::findAll() const {
    std::vector<models::BookInfo> result;
    result.reserve(books_.size());

    for (const auto& entry : books_) {
        result.push_back(toInfo(*entry.second));
    }

    return result;
}

bool BookRepository::update(std::unique_ptr<models::Book> book) {
    if (!book) {
        throw std::invalid_argument("Book cannot be null");
    }

    const int id = book->getId();
    const auto it = books_.find(id);

    if (it == books_.end()) {
        return false;
    }

    it->second = std::move(book);
    return true;
}

bool BookRepository::remove(int id) {
    return books_.erase(id) > 0;
}

}
