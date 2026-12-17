#pragma once

#include "criteria/IBookCriteria.hpp"

#include <memory>
#include <vector>

namespace bookstore::criteria {

class AndCriteria : public IBookCriteria {
private:
    const std::vector<std::unique_ptr<IBookCriteria>> children_;

public:
    explicit AndCriteria(std::vector<std::unique_ptr<IBookCriteria>> children);

    bool matches(const models::BookInfo& book) const override;
};

class OrCriteria : public IBookCriteria {
private:
    const std::vector<std::unique_ptr<IBookCriteria>> children_;

public:
    explicit OrCriteria(std::vector<std::unique_ptr<IBookCriteria>> children);

    bool matches(const models::BookInfo& book) const override;
};

class OneOfCriteria : public IBookCriteria {
private:
    const std::vector<std::unique_ptr<IBookCriteria>> children_;

public:
    explicit OneOfCriteria(std::vector<std::unique_ptr<IBookCriteria>> children);

    bool matches(const models::BookInfo& book) const override;
};

class NotCriteria : public IBookCriteria {
private:
    const std::unique_ptr<IBookCriteria> child_;

public:
    explicit NotCriteria(std::unique_ptr<IBookCriteria> child);

    bool matches(const models::BookInfo& book) const override;
};

}
