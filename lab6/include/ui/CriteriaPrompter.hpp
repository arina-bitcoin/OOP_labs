#pragma once

#include "criteria/IBookCriteria.hpp"
#include "factories/ICriteriaComposer.hpp"
#include "factories/ICriteriaFactory.hpp"
#include "ui/ConsoleInput.hpp"

#include <memory>

namespace bookstore::ui {

class CriteriaPrompter {
private:
    const factories::ICriteriaFactory& criteriaFactory_;
    const factories::ICriteriaComposerCatalog& composers_;
    ConsoleInput input_;

public:
    CriteriaPrompter(
        const factories::ICriteriaFactory& criteriaFactory, const factories::ICriteriaComposerCatalog& composers);

    std::unique_ptr<criteria::IBookCriteria> prompt() const;
};

}
