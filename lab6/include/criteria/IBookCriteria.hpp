#pragma once

#include "models/BookInfo.hpp"

namespace bookstore::criteria {

class IBookCriteria {
public:
    virtual ~IBookCriteria() = default;

    virtual bool matches(const models::BookInfo& book) const = 0;
};

}
