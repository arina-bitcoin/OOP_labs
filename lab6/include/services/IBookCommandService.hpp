#pragma once

#include "common/Attributes.hpp"
#include "criteria/IBookCriteria.hpp"

#include <cstddef>
#include <string>

namespace bookstore::services {

class IBookCommandService {
public:
    virtual ~IBookCommandService() = default;

    virtual void addBook(const std::string& type, const common::Attributes& attributes) = 0;
    virtual bool updateBook(int id, const std::string& type, const common::Attributes& attributes) = 0;
    virtual bool removeBook(int id) = 0;
    virtual std::size_t removeBooksByCriteria(const criteria::IBookCriteria& criterion) = 0;
};

}
