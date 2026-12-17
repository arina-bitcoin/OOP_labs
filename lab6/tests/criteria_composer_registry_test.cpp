#include "factories/CriteriaComposerRegistry.hpp"

#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

#include <gtest/gtest.h>

#include "common/Attributes.hpp"
#include "criteria/IsbnCriteria.hpp"
#include "criteria/PriceRangeCriteria.hpp"
#include "criteria/TitleCriteria.hpp"
#include "factories/CriteriaComposers.hpp"
#include "factories/CriteriaConfiguration.hpp"
#include "factories/CriteriaRegistry.hpp"
#include "models/BookInfo.hpp"

namespace bookstore::factories {
namespace {

class UnsortedComposerCatalog : public ICriteriaComposerCatalog {
public:
    std::vector<std::string> registeredModes() const override {
        return {"oneOf", "and", "not"};
    }

    const ICriteriaComposer& composerFor(const std::string& mode) const override {
        static const AndCriteriaComposer composer;
        (void)mode;
        return composer;
    }
};

TEST(CriteriaComposerRegistryTest, RegistersAndComposesModes) {
    CriteriaComposerRegistry registry;
    registry.registerComposer("and", std::make_unique<AndCriteriaComposer>());
    registry.registerComposer("not", std::make_unique<NotCriteriaComposer>());
    registry.registerComposer("oneOf", std::make_unique<OneOfCriteriaComposer>());

    models::BookInfo book;
    book.isbn = "ISBN-1";
    book.title = "Clean Code";
    book.price = 500.0;

    std::vector<std::unique_ptr<criteria::IBookCriteria>> children;
    children.push_back(std::make_unique<criteria::IsbnCriteria>("ISBN-1"));
    children.push_back(std::make_unique<criteria::PriceRangeCriteria>(400.0, 600.0));

    EXPECT_EQ(registry.composerFor("not").minChildren(), 1U);
    EXPECT_EQ(registry.composerFor("not").maxChildren(), 1U);
    EXPECT_EQ(registry.composerFor("and").maxChildren(), 64U);
    EXPECT_EQ(registry.composerFor("oneOf").minChildren(), 2U);
    EXPECT_EQ(registry.registeredModes(), std::vector<std::string>({"and", "not", "oneOf"}));
    EXPECT_TRUE(registry.composerFor("and").compose(std::move(children))->matches(book));
}

TEST(CriteriaComposerRegistryTest, ValidatesConfigurationWithoutRequiringSortedModes) {
    CriteriaRegistry criteria;
    criteria.registerCriteria(
        "isbn", [](const common::Attributes&) { return std::make_unique<criteria::IsbnCriteria>("ISBN-1"); }, {});
    const UnsortedComposerCatalog composers;

    EXPECT_NO_THROW(validateCriteriaConfiguration(criteria, composers));

    criteria.registerCriteria(
        "and", [](const common::Attributes&) { return std::make_unique<criteria::TitleCriteria>("A"); }, {});
    EXPECT_THROW(validateCriteriaConfiguration(criteria, composers), std::invalid_argument);
}

TEST(CriteriaComposerRegistryTest_Throw, RejectsInvalidRegistrationAndArity) {
    CriteriaComposerRegistry registry;
    registry.registerComposer("not", std::make_unique<NotCriteriaComposer>());

    EXPECT_THROW(registry.registerComposer("", std::make_unique<AndCriteriaComposer>()), std::invalid_argument);
    EXPECT_THROW(registry.registerComposer("empty", nullptr), std::invalid_argument);
    EXPECT_THROW(registry.registerComposer("not", std::make_unique<NotCriteriaComposer>()), std::invalid_argument);
    EXPECT_THROW(registry.composerFor("missing"), std::invalid_argument);

    std::vector<std::unique_ptr<criteria::IBookCriteria>> twoChildren;
    twoChildren.push_back(std::make_unique<criteria::TitleCriteria>("A"));
    twoChildren.push_back(std::make_unique<criteria::TitleCriteria>("B"));
    EXPECT_THROW(registry.composerFor("not").compose(std::move(twoChildren)), std::invalid_argument);
}

}
}
