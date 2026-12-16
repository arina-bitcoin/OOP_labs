#include "services/AuthorCommandService.hpp"

#include <stdexcept>

namespace bookstore::services {

AuthorCommandService::AuthorCommandService(
    repositories::IAuthorRepository& authorRepository, const repositories::IBookReader& bookRepository)
    : authorRepository_(authorRepository), bookRepository_(bookRepository) {}

void AuthorCommandService::addAuthor(const models::Author& author) {
    authorRepository_.add(author);
}

bool AuthorCommandService::updateAuthor(const models::Author& author) {
    return authorRepository_.update(author);
}

bool AuthorCommandService::removeAuthor(int id) {
    for (const auto& book : bookRepository_.findAll()) {
        if (book.authorId == id) {
            throw std::domain_error("Cannot remove author with existing books");
        }
    }

    return authorRepository_.remove(id);
}

}
