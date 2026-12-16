#pragma once

#include "models/BookInfo.hpp"

#include <optional>
#include <vector>

namespace bookstore::repositories {

class IBookReader {
public:
    virtual ~IBookReader() = default;

    virtual std::optional<models::BookInfo> findById(int id) const = 0;
    virtual std::vector<models::BookInfo> findAll() const = 0;
};

}
