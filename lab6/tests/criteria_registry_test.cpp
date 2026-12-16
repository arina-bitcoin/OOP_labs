#include "factories/CriteriaRegistry.hpp"

#include <memory>
#include <stdexcept>
#include <string>

#include <gtest/gtest.h>

#include "criteria/IsbnCriteria.hpp"
#include "criteria/TitleCriteria.hpp"
#include "models/PaperBook.hpp"

namespace bookstore::factories {
namespace {

TEST(CriteriaRegistryTest, CreatesRegisteredCriteria) {
    CriteriaRegistry registry;
    registry.registerCriteria(
        "isbn", [](const std::string& value) { return std::make_unique<criteria::IsbnCriteria>(value); });
    registry.registerCriteria(
        "title", [](const std::string& value) { return std::make_unique<criteria::TitleCriteria>(value); });

    const models::PaperBook book(1, "ISBN-1", "Clean Architecture", 1, 500.0, 400, "Hardcover");

    EXPECT_TRUE(registry.create("isbn", "ISBN-1")->matches(book));
    EXPECT_TRUE(registry.create("title", "Architecture")->matches(book));
}

TEST(CriteriaRegistryTest_Throw, RejectsInvalidRegistration) {
    CriteriaRegistry registry;
    const auto creator = [](const std::string& value) { return std::make_unique<criteria::IsbnCriteria>(value); };
    registry.registerCriteria("isbn", creator);

    EXPECT_THROW(registry.registerCriteria("", creator), std::invalid_argument);
    EXPECT_THROW(registry.registerCriteria("empty", nullptr), std::invalid_argument);
    EXPECT_THROW(registry.registerCriteria("isbn", creator), std::invalid_argument);
}

TEST(CriteriaRegistryTest_Throw, RejectsUnknownKeyAndNullCreatorResult) {
    CriteriaRegistry registry;
    registry.registerCriteria("broken", [](const std::string&) { return std::unique_ptr<criteria::IBookCriteria>{}; });

    EXPECT_THROW(registry.create("unknown", "value"), std::invalid_argument);
    EXPECT_THROW(registry.create("broken", "value"), std::runtime_error);
}

}
}
