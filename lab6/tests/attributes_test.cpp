#include "common/Attributes.hpp"

#include <stdexcept>
#include <string>

#include <gtest/gtest.h>

namespace bookstore::common {
namespace {

TEST(AttributesTest, StoresAndParsesTypedValues) {
    Attributes attributes;
    attributes.set("title", std::string("The Hobbit"));
    attributes.set("pageCount", 300);
    attributes.set("price", 499.99);

    EXPECT_TRUE(attributes.contains("title"));
    EXPECT_EQ(attributes.getString("title"), "The Hobbit");
    EXPECT_EQ(attributes.getInt("pageCount"), 300);
    EXPECT_DOUBLE_EQ(attributes.getDouble("price"), 499.99);
    EXPECT_EQ(attributes.entries().size(), 3U);
}

TEST(AttributesTest_Throw, RejectsMissingKeys) {
    const Attributes attributes;

    EXPECT_THROW(attributes.getString("missing"), std::invalid_argument);
    EXPECT_THROW(attributes.getInt("missing"), std::invalid_argument);
    EXPECT_THROW(attributes.getDouble("missing"), std::invalid_argument);
}

TEST(AttributesTest_Throw, RejectsMalformedNumbers) {
    Attributes attributes;
    attributes.set("badInt", std::string("12abc"));
    attributes.set("empty", std::string(""));
    attributes.set("nan", std::string("nan"));
    attributes.set("overflow", std::string("999999999999999999999999"));

    EXPECT_THROW(attributes.getInt("badInt"), std::invalid_argument);
    EXPECT_THROW(attributes.getInt("empty"), std::invalid_argument);
    EXPECT_THROW(attributes.getInt("overflow"), std::invalid_argument);
    EXPECT_THROW(attributes.getDouble("nan"), std::invalid_argument);
    EXPECT_THROW(attributes.getDouble("empty"), std::invalid_argument);
}

TEST(AttributesTest, OverwritesExistingKey) {
    Attributes attributes;
    attributes.set("count", 1);
    attributes.set("count", 5);

    EXPECT_EQ(attributes.getInt("count"), 5);
    EXPECT_EQ(attributes.entries().size(), 1U);
}

}
}
