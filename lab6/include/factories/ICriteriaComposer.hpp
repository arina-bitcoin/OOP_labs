#pragma once

#include "criteria/IBookCriteria.hpp"

#include <cstddef>
#include <memory>
#include <string>
#include <vector>

namespace bookstore::factories {

class ICriteriaComposer {
public:
    virtual ~ICriteriaComposer() = default;

    virtual std::size_t minChildren() const = 0;
    virtual std::size_t maxChildren() const = 0;
    virtual std::unique_ptr<criteria::IBookCriteria> compose(
        std::vector<std::unique_ptr<criteria::IBookCriteria>> children) const = 0;
};

class ICriteriaComposerCatalog {
public:
    virtual ~ICriteriaComposerCatalog() = default;

    virtual bool hasComposer(const std::string& mode) const = 0;
    virtual std::vector<std::string> registeredModes() const = 0;
    virtual const ICriteriaComposer& composerFor(const std::string& mode) const = 0;
};

}
