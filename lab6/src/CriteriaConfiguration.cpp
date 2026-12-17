#include "factories/CriteriaConfiguration.hpp"

#include <algorithm>
#include <stdexcept>
#include <string>
#include <vector>

namespace bookstore::factories {

void validateCriteriaConfiguration(const ICriteriaFactory& criteriaFactory, const ICriteriaComposerCatalog& composers) {
    const std::vector<std::string> modes = composers.registeredModes();

    for (const auto& key : criteriaFactory.registeredKeys()) {
        if (std::find(modes.begin(), modes.end(), key) != modes.end()) {
            throw std::invalid_argument("Criteria key conflicts with composition mode: " + key);
        }
    }
}

}
