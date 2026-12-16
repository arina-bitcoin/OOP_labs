#pragma once

#include "models/Author.hpp"
#include "repositories/IAuthorRepository.hpp"
#include "repositories/IBookReader.hpp"
#include "services/IAuthorCommandService.hpp"

namespace bookstore::services {

class AuthorCommandService : public IAuthorCommandService {
private:
    repositories::IAuthorRepository& authorRepository_;
    const repositories::IBookReader& bookRepository_;

public:
    AuthorCommandService(
        repositories::IAuthorRepository& authorRepository, const repositories::IBookReader& bookRepository);

    void addAuthor(const models::Author& author) override;
    bool updateAuthor(const models::Author& author) override;
    bool removeAuthor(int id) override;
};

}
