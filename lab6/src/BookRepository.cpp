#include "repositories/BookRepository.hpp"

#include <stdexcept>
#include <utility>

namespace bookstore::repositories {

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

const models::Book* BookRepository::findById(int id) const {
    const auto it = books_.find(id);

    if (it == books_.end()) {
        return nullptr;
    }

    return it->second.get();
}

std::vector<const models::Book*> BookRepository::findAll() const {
    std::vector<const models::Book*> result;
    result.reserve(books_.size());

    for (const auto& entry : books_) {
        result.push_back(entry.second.get());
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
