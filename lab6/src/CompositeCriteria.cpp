#include "criteria/CompositeCriteria.hpp"

#include <algorithm>
#include <stdexcept>
#include <utility>

namespace bookstore::criteria {

AndCriteria::AndCriteria(std::vector<std::unique_ptr<IBookCriteria>> children) : children_(std::move(children)) {
    if (children_.empty()) {
        throw std::invalid_argument("AND criteria requires at least one child");
    }
}

bool AndCriteria::matches(const models::BookInfo& book) const {
    return std::all_of(children_.begin(), children_.end(), [&book](const auto& child) { return child->matches(book); });
}

OrCriteria::OrCriteria(std::vector<std::unique_ptr<IBookCriteria>> children) : children_(std::move(children)) {
    if (children_.empty()) {
        throw std::invalid_argument("OR criteria requires at least one child");
    }
}

bool OrCriteria::matches(const models::BookInfo& book) const {
    return std::any_of(children_.begin(), children_.end(), [&book](const auto& child) { return child->matches(book); });
}

OneOfCriteria::OneOfCriteria(std::vector<std::unique_ptr<IBookCriteria>> children) : children_(std::move(children)) {
    if (children_.size() < 2) {
        throw std::invalid_argument("ONE OF criteria requires at least two children");
    }
}

bool OneOfCriteria::matches(const models::BookInfo& book) const {
    const auto trueCount =
        std::count_if(children_.begin(), children_.end(), [&book](const auto& child) { return child->matches(book); });
    return trueCount == 1;
}

NotCriteria::NotCriteria(std::unique_ptr<IBookCriteria> child) : child_(std::move(child)) {
    if (!child_) {
        throw std::invalid_argument("NOT criteria requires a child");
    }
}

bool NotCriteria::matches(const models::BookInfo& book) const {
    return !child_->matches(book);
}

}
