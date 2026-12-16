#pragma once

#include "common/Attributes.hpp"
#include "common/FieldDescriptor.hpp"
#include "models/Book.hpp"

#include <memory>
#include <string>
#include <vector>

namespace bookstore::factories {

class IBookFactory {
public:
    virtual ~IBookFactory() = default;

    virtual std::unique_ptr<models::Book> create(
        const std::string& type, const common::Attributes& attributes) const = 0;
    virtual std::vector<std::string> registeredTypes() const = 0;
    virtual std::vector<common::FieldDescriptor> fieldsFor(const std::string& type) const = 0;
};

}
