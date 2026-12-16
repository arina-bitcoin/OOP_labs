#pragma once

#include "models/Book.hpp"

namespace bookstore::criteria {

class IBookCriteria {
public:
    virtual ~IBookCriteria() = default;

    virtual bool matches(const models::Book& book) const = 0;
};

}
