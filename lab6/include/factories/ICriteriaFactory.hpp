#pragma once

#include "common/Attributes.hpp"
#include "common/FieldDescriptor.hpp"
#include "criteria/IBookCriteria.hpp"

#include <memory>
#include <string>
#include <vector>

namespace bookstore::factories {

class ICriteriaFactory {
public:
    virtual ~ICriteriaFactory() = default;

    virtual bool hasCriteria(const std::string& key) const = 0;
    virtual std::unique_ptr<criteria::IBookCriteria> create(
        const std::string& key, const common::Attributes& params) const = 0;
    virtual std::vector<std::string> registeredKeys() const = 0;
    virtual std::vector<common::FieldDescriptor> fieldsFor(const std::string& key) const = 0;
};

}
