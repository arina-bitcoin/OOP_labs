#include "factories/CriteriaComposers.hpp"

#include <memory>
#include <stdexcept>
#include <utility>
#include <vector>

#include "criteria/CompositeCriteria.hpp"

namespace bookstore::factories {
namespace {

constexpr std::size_t kMaxChildren = 64;

}

std::size_t NotCriteriaComposer::minChildren() const {
    return 1;
}

std::size_t NotCriteriaComposer::maxChildren() const {
    return 1;
}

std::unique_ptr<criteria::IBookCriteria> NotCriteriaComposer::compose(
    std::vector<std::unique_ptr<criteria::IBookCriteria>> children) const {
    if (children.size() != 1) {
        throw std::invalid_argument("NOT requires exactly one criterion");
    }

    return std::make_unique<criteria::NotCriteria>(std::move(children.front()));
}

std::size_t AndCriteriaComposer::minChildren() const {
    return 1;
}

std::size_t AndCriteriaComposer::maxChildren() const {
    return kMaxChildren;
}

std::unique_ptr<criteria::IBookCriteria> AndCriteriaComposer::compose(
    std::vector<std::unique_ptr<criteria::IBookCriteria>> children) const {
    return std::make_unique<criteria::AndCriteria>(std::move(children));
}

std::size_t OrCriteriaComposer::minChildren() const {
    return 1;
}

std::size_t OrCriteriaComposer::maxChildren() const {
    return kMaxChildren;
}

std::unique_ptr<criteria::IBookCriteria> OrCriteriaComposer::compose(
    std::vector<std::unique_ptr<criteria::IBookCriteria>> children) const {
    return std::make_unique<criteria::OrCriteria>(std::move(children));
}

std::size_t OneOfCriteriaComposer::minChildren() const {
    return 2;
}

std::size_t OneOfCriteriaComposer::maxChildren() const {
    return kMaxChildren;
}

std::unique_ptr<criteria::IBookCriteria> OneOfCriteriaComposer::compose(
    std::vector<std::unique_ptr<criteria::IBookCriteria>> children) const {
    return std::make_unique<criteria::OneOfCriteria>(std::move(children));
}

}
