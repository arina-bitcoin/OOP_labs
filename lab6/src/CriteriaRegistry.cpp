#include "factories/CriteriaRegistry.hpp"

#include <stdexcept>
#include <utility>

namespace bookstore::factories {

void CriteriaRegistry::registerCriteria(
    std::string key, CriteriaCreator creator, std::vector<common::FieldDescriptor> fields) {
    if (key.empty()) {
        throw std::invalid_argument("Criteria key cannot be empty");
    }

    if (!creator) {
        throw std::invalid_argument("Criteria creator cannot be empty");
    }

    const bool inserted = creators_.emplace(std::move(key), Entry{std::move(creator), std::move(fields)}).second;

    if (!inserted) {
        throw std::invalid_argument("Criteria is already registered");
    }
}

bool CriteriaRegistry::hasCriteria(const std::string& key) const {
    return creators_.contains(key);
}

std::unique_ptr<criteria::IBookCriteria> CriteriaRegistry::create(
    const std::string& key, const common::Attributes& params) const {
    const auto it = creators_.find(key);

    if (it == creators_.end()) {
        throw std::invalid_argument("Unknown criteria: " + key);
    }

    auto criterion = it->second.creator(params);

    if (!criterion) {
        throw std::runtime_error("Criteria creator returned nullptr");
    }

    return criterion;
}

std::vector<std::string> CriteriaRegistry::registeredKeys() const {
    std::vector<std::string> result;
    result.reserve(creators_.size());

    for (const auto& entry : creators_) {
        result.push_back(entry.first);
    }

    return result;
}

std::vector<common::FieldDescriptor> CriteriaRegistry::fieldsFor(const std::string& key) const {
    const auto it = creators_.find(key);

    if (it == creators_.end()) {
        throw std::invalid_argument("Unknown criteria: " + key);
    }

    return it->second.fields;
}

}
