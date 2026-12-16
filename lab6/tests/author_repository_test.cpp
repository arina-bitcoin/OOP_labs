#include "repositories/AuthorRepository.hpp"

#include <optional>
#include <stdexcept>
#include <vector>

#include <gtest/gtest.h>

#include "models/Author.hpp"

namespace bookstore::repositories {
namespace {

TEST(AuthorRepositoryTest, AddsAndFindsAuthorById) {
    AuthorRepository repository;

    repository.add(models::Author(1, "J.R.R.", "Tolkien", "UK"));

    const std::optional<models::Author> found = repository.findById(1);
    ASSERT_TRUE(found.has_value());
    EXPECT_EQ(found->getFullName(), "J.R.R. Tolkien");
}

TEST(AuthorRepositoryTest, ReturnsAllAuthorsOrderedById) {
    AuthorRepository repository;
    repository.add(models::Author(2, "Robert", "Martin", "USA"));
    repository.add(models::Author(1, "J.R.R.", "Tolkien", "UK"));

    const std::vector<models::Author> authors = repository.findAll();

    ASSERT_EQ(authors.size(), 2U);
    EXPECT_EQ(authors[0].getId(), 1);
    EXPECT_EQ(authors[1].getId(), 2);
}

TEST(AuthorRepositoryTest, UpdatesAndRemovesAuthor) {
    AuthorRepository repository;
    repository.add(models::Author(1, "J.R.R.", "Tolkien", "UK"));

    EXPECT_TRUE(repository.update(models::Author(1, "John", "Tolkien", "England")));
    const std::optional<models::Author> updated = repository.findById(1);
    ASSERT_TRUE(updated.has_value());
    EXPECT_EQ(updated->getCountry(), "England");

    EXPECT_TRUE(repository.remove(1));
    EXPECT_FALSE(repository.findById(1).has_value());
}

TEST(AuthorRepositoryTest_Fail, HandlesUnknownAuthor) {
    AuthorRepository repository;

    EXPECT_FALSE(repository.findById(1).has_value());
    EXPECT_TRUE(repository.findAll().empty());
    EXPECT_FALSE(repository.update(models::Author(1, "Missing", "Author", "Nowhere")));
    EXPECT_FALSE(repository.remove(1));
}

TEST(AuthorRepositoryTest_Throw, RejectsDuplicateAuthorId) {
    AuthorRepository repository;
    repository.add(models::Author(1, "J.R.R.", "Tolkien", "UK"));

    EXPECT_THROW(repository.add(models::Author(1, "Another", "Author", "USA")), std::invalid_argument);
    EXPECT_EQ(repository.findAll().size(), 1U);
}

}
}
