#pragma once

#include "models/Order.hpp"

#include <optional>
#include <vector>

namespace bookstore::repositories {

class IOrderReader {
public:
    virtual ~IOrderReader() = default;

    virtual std::optional<models::Order> findById(int id) const = 0;
    virtual std::vector<models::Order> findAll() const = 0;
    virtual std::vector<models::Order> findByBookId(int bookId) const = 0;
};

}
