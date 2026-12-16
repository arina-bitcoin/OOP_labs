#pragma once

#include "common/Attributes.hpp"
#include "common/FieldDescriptor.hpp"
#include "factories/IBookFactory.hpp"
#include "factories/IBookTypeCatalog.hpp"
#include "models/Book.hpp"

#include <functional>
#include <map>
#include <memory>
#include <string>
#include <vector>

namespace bookstore::factories {

class BookRegistry : public IBookFactory, public IBookTypeCatalog {
public:
    using BookCreator = std::function<std::unique_ptr<models::Book>(const common::Attributes&)>;

private:
    struct Entry {
        BookCreator creator;
        std::vector<common::FieldDescriptor> extraFields;
    };

    std::map<std::string, Entry> creators_;

public:
    void registerBookType(std::string type, BookCreator creator, std::vector<common::FieldDescriptor> extraFields = {});

    std::unique_ptr<models::Book> create(const std::string& type, const common::Attributes& attributes) const override;
    std::vector<std::string> registeredTypes() const override;
    std::vector<common::FieldDescriptor> fieldsFor(const std::string& type) const override;
};

}
