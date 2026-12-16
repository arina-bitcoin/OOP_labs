#include "repositories/AuthorRepository.hpp"

#include <stdexcept>

namespace bookstore::repositories {

void AuthorRepository::add(const models::Author& author) {
    const bool inserted = authors_.emplace(author.getId(), author).second;

    if (!inserted) {
        throw std::invalid_argument("Author already exists");
    }
}

std::optional<models::Author> AuthorRepository::findById(int id) const {
    const auto it = authors_.find(id);

    if (it == authors_.end()) {
        return std::nullopt;
    }

    return it->second;
}

std::vector<models::Author> AuthorRepository::findAll() const {
    std::vector<models::Author> result;
    result.reserve(authors_.size());

    for (const auto& entry : authors_) {
        result.push_back(entry.second);
    }

    return result;
}

bool AuthorRepository::update(const models::Author& author) {
    const auto it = authors_.find(author.getId());

    if (it == authors_.end()) {
        return false;
    }

    it->second = author;
    return true;
}

bool AuthorRepository::remove(int id) {
    return authors_.erase(id) > 0;
}

}
