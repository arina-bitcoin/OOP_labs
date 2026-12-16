#include "models/Author.hpp"

#include <stdexcept>
#include <string>

#include <gtest/gtest.h>

namespace bookstore::models {
namespace {

TEST(AuthorTest, CreatesAuthorAndBuildsFullName) {
    const Author author(1, "J.R.R.", "Tolkien", "United Kingdom");

    EXPECT_EQ(author.getId(), 1);
    EXPECT_EQ(author.getFirstName(), "J.R.R.");
    EXPECT_EQ(author.getLastName(), "Tolkien");
    EXPECT_EQ(author.getFullName(), "J.R.R. Tolkien");
    EXPECT_EQ(author.getCountry(), "United Kingdom");
}

TEST(AuthorTest, UpdatesMutableFields) {
    Author author(1, "John", "Tolkien", "UK");

    author.setFirstName("Robert");
    author.setLastName("Martin");
    author.setCountry("USA");

    EXPECT_EQ(author.getFirstName(), "Robert");
    EXPECT_EQ(author.getLastName(), "Martin");
    EXPECT_EQ(author.getFullName(), "Robert Martin");
    EXPECT_EQ(author.getCountry(), "USA");
}

TEST(AuthorTest, ComparesAuthorsById) {
    const Author first(1, "A", "B", "C");
    const Author sameId(1, "X", "Y", "Z");
    const Author second(2, "A", "B", "C");

    EXPECT_TRUE(first < second);
    EXPECT_FALSE(second < first);
    EXPECT_TRUE(first == sameId);
    EXPECT_FALSE(first == second);
}

TEST(AuthorTest_Throw, RejectsInvalidConstructorArguments) {
    EXPECT_THROW(Author(-1, "First", "Last", "Country"), std::invalid_argument);
    EXPECT_THROW(Author(1, "", "Last", "Country"), std::invalid_argument);
    EXPECT_THROW(Author(1, "First", "", "Country"), std::invalid_argument);
}

TEST(AuthorTest_Throw, RejectsEmptyNamesInSetters) {
    Author author(1, "First", "Last", "Country");

    EXPECT_THROW(author.setFirstName(""), std::invalid_argument);
    EXPECT_THROW(author.setLastName(""), std::invalid_argument);
    EXPECT_EQ(author.getFirstName(), "First");
    EXPECT_EQ(author.getLastName(), "Last");
}

}
}
