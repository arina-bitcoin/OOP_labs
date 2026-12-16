#include "factories/BookRegistry.hpp"

#include <stdexcept>
#include <utility>

namespace bookstore::factories {
namespace {

std::vector<common::FieldDescriptor> commonBookFields() {
    return {
        {"id", "Book ID: ", common::FieldKind::Int},
        {"isbn", "ISBN: ", common::FieldKind::String},
        {"title", "Title: ", common::FieldKind::String},
        {"authorId", "Author ID: ", common::FieldKind::Int},
        {"price", "Price: ", common::FieldKind::Double},
    };
}

}

void BookRegistry::registerBookType(
    std::string type, BookCreator creator, std::vector<common::FieldDescriptor> extraFields) {
    if (type.empty()) {
        throw std::invalid_argument("Book type cannot be empty");
    }

    if (!creator) {
        throw std::invalid_argument("Book creator cannot be empty");
    }

    const bool inserted = creators_.emplace(std::move(type), Entry{std::move(creator), std::move(extraFields)}).second;

    if (!inserted) {
        throw std::invalid_argument("Book type is already registered");
    }
}

std::unique_ptr<models::Book> BookRegistry::create(
    const std::string& type, const common::Attributes& attributes) const {
    const auto it = creators_.find(type);

    if (it == creators_.end()) {
        throw std::invalid_argument("Unknown book type: " + type);
    }

    auto book = it->second.creator(attributes);

    if (!book) {
        throw std::runtime_error("Book creator returned nullptr");
    }

    if (book->getBookType() != type) {
        throw std::runtime_error("Book type mismatch for registered key: " + type);
    }

    return book;
}

std::vector<std::string> BookRegistry::registeredTypes() const {
    std::vector<std::string> result;
    result.reserve(creators_.size());

    for (const auto& entry : creators_) {
        result.push_back(entry.first);
    }

    return result;
}

std::vector<common::FieldDescriptor> BookRegistry::fieldsFor(const std::string& type) const {
    const auto it = creators_.find(type);

    if (it == creators_.end()) {
        throw std::invalid_argument("Unknown book type: " + type);
    }

    std::vector<common::FieldDescriptor> result = commonBookFields();
    result.insert(result.end(), it->second.extraFields.begin(), it->second.extraFields.end());
    return result;
}

}
