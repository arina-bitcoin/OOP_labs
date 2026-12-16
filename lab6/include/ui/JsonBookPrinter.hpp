#pragma once

#include "models/BookInfo.hpp"
#include "ui/IBookPrinter.hpp"

#include <string>

namespace bookstore::ui {

class JsonBookPrinter : public IBookPrinter {
public:
    std::string format(const models::BookInfo& book) const override;
};

}
