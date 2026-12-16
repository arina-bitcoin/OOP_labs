#pragma once

#include "models/Author.hpp"

#include <optional>
#include <vector>

namespace bookstore::services {

class IAuthorQueryService {
public:
    virtual ~IAuthorQueryService() = default;

    virtual std::optional<models::Author> getAuthorById(int id) const = 0;
    virtual std::vector<models::Author> getAllAuthors() const = 0;
};

}
