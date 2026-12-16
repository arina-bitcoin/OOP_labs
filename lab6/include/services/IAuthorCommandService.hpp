#pragma once

#include "models/Author.hpp"

namespace bookstore::services {

class IAuthorCommandService {
public:
    virtual ~IAuthorCommandService() = default;

    virtual void addAuthor(const models::Author& author) = 0;
    virtual bool updateAuthor(const models::Author& author) = 0;
    virtual bool removeAuthor(int id) = 0;
};

}
