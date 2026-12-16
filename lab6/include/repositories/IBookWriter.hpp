#pragma once

#include "models/Book.hpp"

#include <memory>

namespace bookstore::repositories {

class IBookWriter {
public:
    virtual ~IBookWriter() = default;

    virtual void add(std::unique_ptr<models::Book> book) = 0;
    virtual bool update(std::unique_ptr<models::Book> book) = 0;
    virtual bool remove(int id) = 0;
};

}
