#pragma once

#include "models/Author.hpp"

#include <optional>
#include <vector>

namespace bookstore::repositories {

class IAuthorRepository {
public:
    virtual ~IAuthorRepository() = default;

    virtual void add(const models::Author& author) = 0;
    virtual std::optional<models::Author> findById(int id) const = 0;
    virtual std::vector<models::Author> findAll() const = 0;
    virtual bool update(const models::Author& author) = 0;
    virtual bool remove(int id) = 0;
};

}
