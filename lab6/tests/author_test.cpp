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

TEST(AuthorTest_Throw, RejectsInvalidConstructorArguments) {
    EXPECT_THROW(Author(-1, "First", "Last", "Country"), std::invalid_argument);
    EXPECT_THROW(Author(1, "", "Last", "Country"), std::invalid_argument);
    EXPECT_THROW(Author(1, "First", "", "Country"), std::invalid_argument);
}

}
}
