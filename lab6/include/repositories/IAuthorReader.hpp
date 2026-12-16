#pragma once

#include "models/Author.hpp"

#include <optional>
#include <vector>

namespace bookstore::repositories {

class IAuthorReader {
public:
    virtual ~IAuthorReader() = default;

    virtual std::optional<models::Author> findById(int id) const = 0;
    virtual std::vector<models::Author> findAll() const = 0;
};

}
