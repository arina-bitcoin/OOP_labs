#include "factories/CriteriaRegistry.hpp"

#include <stdexcept>
#include <utility>

namespace bookstore::factories {

void CriteriaRegistry::registerCriteria(std::string key, CriteriaCreator creator) {
    if (key.empty()) {
        throw std::invalid_argument("Criteria key cannot be empty");
    }

    if (!creator) {
        throw std::invalid_argument("Criteria creator cannot be empty");
    }

    const bool inserted = creators_.emplace(std::move(key), std::move(creator)).second;

    if (!inserted) {
        throw std::invalid_argument("Criteria is already registered");
    }
}

std::unique_ptr<criteria::IBookCriteria> CriteriaRegistry::create(
    const std::string& key, const std::string& value) const {
    const auto it = creators_.find(key);

    if (it == creators_.end()) {
        throw std::invalid_argument("Unknown criteria: " + key);
    }

    auto criterion = it->second(value);

    if (!criterion) {
        throw std::runtime_error("Criteria creator returned nullptr");
    }

    return criterion;
}

}
