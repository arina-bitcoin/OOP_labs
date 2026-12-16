#include "criteria/IsbnCriteria.hpp"

#include <stdexcept>
#include <string>

#include <gtest/gtest.h>

#include "criteria/TitleCriteria.hpp"
#include "models/PaperBook.hpp"

namespace bookstore::criteria {
namespace {

const models::PaperBook kBook(1, "978-5-17-000001-1", "The Lord of the Rings", 1, 1200.0, 1100, "Hardcover");

TEST(CriteriaTest, MatchesBookByExactIsbn) {
    const IsbnCriteria criterion("978-5-17-000001-1");

    EXPECT_TRUE(criterion.matches(kBook));
}

TEST(CriteriaTest, MatchesBookByTitleSubstring) {
    const TitleCriteria fullMatch("The Lord of the Rings");
    const TitleCriteria partialMatch("Lord of");

    EXPECT_TRUE(fullMatch.matches(kBook));
    EXPECT_TRUE(partialMatch.matches(kBook));
}

TEST(CriteriaTest_Fail, DoesNotMatchDifferentIsbnOrCaseMismatchedTitle) {
    const IsbnCriteria wrongIsbn("978-5-17-999999-9");
    const TitleCriteria wrongCase("lord of");

    EXPECT_FALSE(wrongIsbn.matches(kBook));
    EXPECT_FALSE(wrongCase.matches(kBook));
}

TEST(CriteriaTest_Throw, RejectsEmptyCriteriaValues) {
    EXPECT_THROW(IsbnCriteria(""), std::invalid_argument);
    EXPECT_THROW(TitleCriteria(""), std::invalid_argument);
}

}
}
