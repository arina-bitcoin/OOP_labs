#pragma once

#include "common/Attributes.hpp"
#include "models/Book.hpp"

#include <memory>
#include <string>

namespace bookstore::factories {

class IBookFactory {
public:
    virtual ~IBookFactory() = default;

    virtual std::unique_ptr<models::Book> create(
        const std::string& type, const common::Attributes& attributes) const = 0;
};

}
