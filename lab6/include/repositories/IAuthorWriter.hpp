#pragma once

#include "models/Author.hpp"

namespace bookstore::repositories {

class IAuthorWriter {
public:
    virtual ~IAuthorWriter() = default;

    virtual void add(const models::Author& author) = 0;
    virtual bool update(const models::Author& author) = 0;
    virtual bool remove(int id) = 0;
};

}
