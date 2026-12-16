#include "services/AuthorQueryService.hpp"

namespace bookstore::services {

AuthorQueryService::AuthorQueryService(const repositories::IAuthorReader& authorRepository)
    : authorRepository_(authorRepository) {}

std::optional<models::Author> AuthorQueryService::getAuthorById(int id) const {
    return authorRepository_.findById(id);
}

std::vector<models::Author> AuthorQueryService::getAllAuthors() const {
    return authorRepository_.findAll();
}

}
