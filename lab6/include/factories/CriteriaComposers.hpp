#pragma once

#include "factories/ICriteriaComposer.hpp"

#include <cstddef>
#include <limits>
#include <memory>
#include <vector>

namespace bookstore::factories {

class NotCriteriaComposer : public ICriteriaComposer {
public:
    std::size_t minChildren() const override;
    std::size_t maxChildren() const override;
    std::unique_ptr<criteria::IBookCriteria> compose(
        std::vector<std::unique_ptr<criteria::IBookCriteria>> children) const override;
};

class AndCriteriaComposer : public ICriteriaComposer {
public:
    std::size_t minChildren() const override;
    std::size_t maxChildren() const override;
    std::unique_ptr<criteria::IBookCriteria> compose(
        std::vector<std::unique_ptr<criteria::IBookCriteria>> children) const override;
};

class OrCriteriaComposer : public ICriteriaComposer {
public:
    std::size_t minChildren() const override;
    std::size_t maxChildren() const override;
    std::unique_ptr<criteria::IBookCriteria> compose(
        std::vector<std::unique_ptr<criteria::IBookCriteria>> children) const override;
};

class XorCriteriaComposer : public ICriteriaComposer {
public:
    std::size_t minChildren() const override;
    std::size_t maxChildren() const override;
    std::unique_ptr<criteria::IBookCriteria> compose(
        std::vector<std::unique_ptr<criteria::IBookCriteria>> children) const override;
};

}
