#pragma once

#include "models/Author.hpp"
#include "repositories/IAuthorReader.hpp"
#include "services/IAuthorQueryService.hpp"

#include <optional>
#include <vector>

namespace bookstore::services {

class AuthorQueryService : public IAuthorQueryService {
private:
    const repositories::IAuthorReader& authorRepository_;

public:
    explicit AuthorQueryService(const repositories::IAuthorReader& authorRepository);

    std::optional<models::Author> getAuthorById(int id) const override;
    std::vector<models::Author> getAllAuthors() const override;
};

}
