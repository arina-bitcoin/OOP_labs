#pragma once

#include "common/Attributes.hpp"
#include "common/FieldDescriptor.hpp"
#include "criteria/IBookCriteria.hpp"
#include "factories/ICriteriaFactory.hpp"

#include <functional>
#include <map>
#include <memory>
#include <string>
#include <vector>

namespace bookstore::factories {

class CriteriaRegistry : public ICriteriaFactory {
public:
    using CriteriaCreator = std::function<std::unique_ptr<criteria::IBookCriteria>(const common::Attributes&)>;

private:
    struct Entry {
        CriteriaCreator creator;
        std::vector<common::FieldDescriptor> fields;
    };

    std::map<std::string, Entry> creators_;

public:
    void registerCriteria(std::string key, CriteriaCreator creator, std::vector<common::FieldDescriptor> fields);

    bool hasCriteria(const std::string& key) const override;
    std::unique_ptr<criteria::IBookCriteria> create(
        const std::string& key, const common::Attributes& params) const override;
    std::vector<std::string> registeredKeys() const override;
    std::vector<common::FieldDescriptor> fieldsFor(const std::string& key) const override;
};

}
