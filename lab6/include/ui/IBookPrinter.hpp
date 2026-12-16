#pragma once

#include "models/BookInfo.hpp"

#include <string>

namespace bookstore::ui {

class IBookPrinter {
public:
    virtual ~IBookPrinter() = default;

    virtual std::string format(const models::BookInfo& book) const = 0;
};

}
