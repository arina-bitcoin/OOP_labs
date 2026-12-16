#pragma once

#include "models/Book.hpp"

#include <memory>
#include <vector>

namespace bookstore::repositories {

class IBookRepository {
public:
    virtual ~IBookRepository() = default;

    virtual void add(std::unique_ptr<models::Book> book) = 0;
    virtual const models::Book* findById(int id) const = 0;
    virtual std::vector<const models::Book*> findAll() const = 0;
    virtual bool update(std::unique_ptr<models::Book> book) = 0;
    virtual bool remove(int id) = 0;
};

}
