#include "factories/CriteriaComposerRegistry.hpp"

#include <stdexcept>
#include <utility>

namespace bookstore::factories {

void CriteriaComposerRegistry::registerComposer(std::string mode, std::unique_ptr<ICriteriaComposer> composer) {
    if (mode.empty() || !composer) {
        throw std::invalid_argument("Invalid criteria composer registration");
    }

    const bool inserted = composers_.emplace(std::move(mode), std::move(composer)).second;

    if (!inserted) {
        throw std::invalid_argument("Criteria composer is already registered");
    }
}

bool CriteriaComposerRegistry::hasComposer(const std::string& mode) const {
    return composers_.contains(mode);
}

std::vector<std::string> CriteriaComposerRegistry::registeredModes() const {
    std::vector<std::string> result;
    result.reserve(composers_.size());

    for (const auto& entry : composers_) {
        result.push_back(entry.first);
    }

    return result;
}

const ICriteriaComposer& CriteriaComposerRegistry::composerFor(const std::string& mode) const {
    const auto it = composers_.find(mode);

    if (it == composers_.end()) {
        throw std::invalid_argument("Unknown criteria or composition mode: " + mode);
    }

    return *it->second;
}

}
