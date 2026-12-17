#include "ui/CriteriaPrompter.hpp"

#include <cstddef>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

namespace bookstore::ui {

CriteriaPrompter::CriteriaPrompter(
    const factories::ICriteriaFactory& criteriaFactory, const factories::ICriteriaComposerCatalog& composers)
    : criteriaFactory_(criteriaFactory), composers_(composers) {}

std::unique_ptr<criteria::IBookCriteria> CriteriaPrompter::prompt() const {
    std::cout << "Available criteria: ";
    for (const auto& key : criteriaFactory_.registeredKeys()) {
        std::cout << key << ' ';
    }
    std::cout << "| modes: ";
    for (const auto& mode : composers_.registeredModes()) {
        std::cout << mode << ' ';
    }
    std::cout << '\n';

    const std::string choice = input_.readString("Criterion or mode: ");

    if (criteriaFactory_.hasCriteria(choice)) {
        const auto params = input_.readAttributes(criteriaFactory_.fieldsFor(choice));
        return criteriaFactory_.create(choice, params);
    }

    const factories::ICriteriaComposer& composer = composers_.composerFor(choice);
    std::size_t count = composer.minChildren();

    if (composer.maxChildren() > 1) {
        const int requested = input_.readInt("Number of criteria: ");
        count = requested > 0 ? static_cast<std::size_t>(requested) : 0;
    }

    if (count < composer.minChildren() || count > composer.maxChildren()) {
        throw std::invalid_argument("Mode '" + choice + "' accepts from " + std::to_string(composer.minChildren()) +
                                    " to " + std::to_string(composer.maxChildren()) + " criteria");
    }

    std::vector<std::unique_ptr<criteria::IBookCriteria>> children;

    for (std::size_t i = 0; i < count; ++i) {
        children.push_back(prompt());
    }

    return composer.compose(std::move(children));
}

}
