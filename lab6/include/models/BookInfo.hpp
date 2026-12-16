#pragma once

#include "common/Attributes.hpp"

#include <string>

namespace bookstore::models {

struct BookInfo {
    int id{0};
    std::string isbn;
    std::string title;
    int authorId{0};
    std::string authorName;
    std::string bookType;
    double price{0.0};
    common::Attributes attributes;
};

}
