#pragma once

#include "common/FieldDescriptor.hpp"

#include <string>
#include <vector>

namespace bookstore::factories {

class IBookTypeCatalog {
public:
    virtual ~IBookTypeCatalog() = default;

    virtual std::vector<std::string> registeredTypes() const = 0;
    virtual std::vector<common::FieldDescriptor> fieldsFor(const std::string& type) const = 0;
};

}
