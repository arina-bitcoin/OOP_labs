#pragma once

#include "common/Attributes.hpp"
#include "common/FieldDescriptor.hpp"

#include <string>
#include <vector>

namespace bookstore::ui {

class ConsoleInput {
public:
    int readInt(const std::string& message) const;
    double readDouble(const std::string& message) const;
    std::string readString(const std::string& message) const;
    common::Attributes readAttributes(const std::vector<common::FieldDescriptor>& fields) const;
};

}
