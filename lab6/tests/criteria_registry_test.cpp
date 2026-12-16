#include "factories/CriteriaRegistry.hpp"

#include <memory>
#include <stdexcept>
#include <string>

#include <gtest/gtest.h>

#include "common/Attributes.hpp"
#include "criteria/IsbnCriteria.hpp"
#include "models/BookInfo.hpp"

namespace bookstore::factories {
namespace {

TEST(CriteriaRegistryTest, CreatesRegisteredCriteriaWithParams) {
    CriteriaRegistry registry;
    registry.registerCriteria(std::string(criteria::IsbnCriteria::kKey),
        [](const common::Attributes& params) {
            return std::make_unique<criteria::IsbnCriteria>(params.getString(criteria::IsbnCriteria::kIsbnParamKey));
        },
        {{criteria::IsbnCriteria::kIsbnParamKey, "ISBN: ", common::FieldKind::String}});

    common::Attributes params;
    params.set(criteria::IsbnCriteria::kIsbnParamKey, std::string("ISBN-1"));

    models::BookInfo book;
    book.isbn = "ISBN-1";

    EXPECT_TRUE(registry.hasCriteria("isbn"));
    EXPECT_FALSE(registry.hasCriteria("unknown"));
    EXPECT_TRUE(registry.create("isbn", params)->matches(book));
    EXPECT_EQ(registry.fieldsFor("isbn").size(), 1U);
    EXPECT_EQ(registry.registeredKeys(), std::vector<std::string>{"isbn"});
}

TEST(CriteriaRegistryTest_Throw, RejectsInvalidRegistrationAndUnknownKey) {
    CriteriaRegistry registry;
    const auto creator = [](const common::Attributes& params) {
        return std::make_unique<criteria::IsbnCriteria>(params.getString(criteria::IsbnCriteria::kIsbnParamKey));
    };
    registry.registerCriteria("isbn", creator, {});
    registry.registerCriteria(
        "broken", [](const common::Attributes&) { return std::unique_ptr<criteria::IBookCriteria>{}; }, {});

    EXPECT_THROW(registry.registerCriteria("", creator, {}), std::invalid_argument);
    EXPECT_THROW(registry.registerCriteria("empty", nullptr, {}), std::invalid_argument);
    EXPECT_THROW(registry.registerCriteria("isbn", creator, {}), std::invalid_argument);
    EXPECT_THROW(registry.create("unknown", {}), std::invalid_argument);
    EXPECT_THROW(registry.fieldsFor("unknown"), std::invalid_argument);
    EXPECT_THROW(registry.create("broken", {}), std::runtime_error);
}

}
}
