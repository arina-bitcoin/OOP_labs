#include "factories/BookRegistry.hpp"

#include <stdexcept>
#include <utility>

namespace bookstore::factories {

void BookRegistry::registerBookType(std::string type, BookCreator creator) {
    if (type.empty()) {
        throw std::invalid_argument("Book type cannot be empty");
    }

    if (!creator) {
        throw std::invalid_argument("Book creator cannot be empty");
    }

    const bool inserted = creators_.emplace(std::move(type), std::move(creator)).second;

    if (!inserted) {
        throw std::invalid_argument("Book type is already registered");
    }
}

std::unique_ptr<models::Book> BookRegistry::create(const std::string& type, const BookData& data) const {
    const auto it = creators_.find(type);

    if (it == creators_.end()) {
        throw std::invalid_argument("Unknown book type: " + type);
    }

    auto book = it->second(data);

    if (!book) {
        throw std::runtime_error("Book creator returned nullptr");
    }

    return book;
}

}
