#include "factories/BookRegistry.hpp"

#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

#include <gtest/gtest.h>

#include "common/Attributes.hpp"
#include "common/FieldDescriptor.hpp"
#include "models/Book.hpp"
#include "models/ElectronicBook.hpp"
#include "models/PaperBook.hpp"

namespace bookstore::factories {
namespace {

common::Attributes makeAttributes(int id, const std::string& title) {
    common::Attributes attributes;
    attributes.set("id", id);
    attributes.set("isbn", std::string("ISBN-") + std::to_string(id));
    attributes.set("title", title);
    attributes.set("authorId", 1);
    attributes.set("price", 100.0);
    return attributes;
}

TEST(BookRegistryTest, CreatesRegisteredTypesAndExposesFieldDescriptors) {
    BookRegistry registry;
    registry.registerBookType(std::string(models::PaperBook::kTypeName),
        [](const common::Attributes& attributes) {
            return std::make_unique<models::PaperBook>(models::PaperBook::fromAttributes(attributes));
        },
        {{"pageCount", "Page count: ", common::FieldKind::Int}, {"coverType", "Cover: ", common::FieldKind::String}});

    common::Attributes attributes = makeAttributes(1, "The Hobbit");
    attributes.set("pageCount", 300);
    attributes.set("coverType", std::string("Hardcover"));

    const std::unique_ptr<models::Book> book = registry.create("paper", attributes);
    const std::vector<common::FieldDescriptor> fields = registry.fieldsFor("paper");

    ASSERT_NE(book, nullptr);
    EXPECT_EQ(book->getBookType(), "paper");
    ASSERT_EQ(fields.size(), 7U);
    EXPECT_EQ(fields[0].key, "id");
    EXPECT_EQ(fields[5].key, "pageCount");
    EXPECT_EQ(registry.registeredTypes(), std::vector<std::string>{"paper"});
}

TEST(BookRegistryTest_Throw, RejectsInvalidRegistration) {
    BookRegistry registry;
    const auto creator = [](const common::Attributes& attributes) {
        return std::make_unique<models::PaperBook>(models::PaperBook::fromAttributes(attributes));
    };
    registry.registerBookType("paper", creator);

    EXPECT_THROW(registry.registerBookType("", creator), std::invalid_argument);
    EXPECT_THROW(registry.registerBookType("empty", nullptr), std::invalid_argument);
    EXPECT_THROW(registry.registerBookType("paper", creator), std::invalid_argument);
}

TEST(BookRegistryTest_Throw, RejectsUnknownTypeNullCreatorAndMismatchedTypeKey) {
    BookRegistry registry;
    registry.registerBookType("broken", [](const common::Attributes&) { return std::unique_ptr<models::Book>{}; });
    registry.registerBookType("wrongKey", [](const common::Attributes& attributes) {
        return std::make_unique<models::ElectronicBook>(models::ElectronicBook::fromAttributes(attributes));
    });

    common::Attributes attributes = makeAttributes(1, "Title");
    attributes.set("fileFormat", std::string("PDF"));
    attributes.set("fileSizeMb", 5.0);

    EXPECT_THROW(registry.create("unknown", attributes), std::invalid_argument);
    EXPECT_THROW(registry.fieldsFor("unknown"), std::invalid_argument);
    EXPECT_THROW(registry.create("broken", attributes), std::runtime_error);
    EXPECT_THROW(registry.create("wrongKey", attributes), std::runtime_error);
}

}
}
