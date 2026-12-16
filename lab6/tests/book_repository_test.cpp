#include "repositories/BookRepository.hpp"

#include <memory>
#include <optional>
#include <stdexcept>
#include <vector>

#include <gtest/gtest.h>

#include "models/Book.hpp"
#include "models/BookInfo.hpp"
#include "models/PaperBook.hpp"

namespace bookstore::repositories {
namespace {

std::unique_ptr<models::Book> makeBook(int id, const std::string& title, double price) {
    return std::make_unique<models::PaperBook>(id, "ISBN-" + std::to_string(id), title, 1, price, 100, "Soft");
}

TEST(BookRepositoryTest, AddsAndFindsBookSnapshotById) {
    BookRepository repository;

    repository.add(makeBook(1, "The Hobbit", 500.0));

    const std::optional<models::BookInfo> found = repository.findById(1);
    ASSERT_TRUE(found.has_value());
    EXPECT_EQ(found->id, 1);
    EXPECT_EQ(found->title, "The Hobbit");
    EXPECT_DOUBLE_EQ(found->price, 500.0);
    EXPECT_EQ(found->bookType, "paper");
    EXPECT_EQ(found->attributes.getInt("pageCount"), 100);
}

TEST(BookRepositoryTest, KeepsPreviouslyReturnedSnapshotsValidAfterUpdateAndRemove) {
    BookRepository repository;
    repository.add(makeBook(1, "Original", 100.0));

    const std::vector<models::BookInfo> before = repository.findAll();
    ASSERT_EQ(before.size(), 1U);

    repository.update(makeBook(1, "Updated", 250.0));
    repository.remove(1);

    EXPECT_EQ(before[0].title, "Original");
    EXPECT_DOUBLE_EQ(before[0].price, 100.0);
    EXPECT_TRUE(repository.findAll().empty());
}

TEST(BookRepositoryTest, ReturnsAllBooksOrderedById) {
    BookRepository repository;
    repository.add(makeBook(3, "Third", 300.0));
    repository.add(makeBook(1, "First", 100.0));
    repository.add(makeBook(2, "Second", 200.0));

    const std::vector<models::BookInfo> books = repository.findAll();

    ASSERT_EQ(books.size(), 3U);
    EXPECT_EQ(books[0].id, 1);
    EXPECT_EQ(books[1].id, 2);
    EXPECT_EQ(books[2].id, 3);
}

TEST(BookRepositoryTest, UpdatesAndRemovesExistingBook) {
    BookRepository repository;
    repository.add(makeBook(1, "Old Title", 100.0));

    EXPECT_TRUE(repository.update(makeBook(1, "New Title", 250.0)));
    EXPECT_EQ(repository.findById(1)->title, "New Title");
    EXPECT_TRUE(repository.remove(1));
    EXPECT_TRUE(repository.findAll().empty());
}

TEST(BookRepositoryTest_Fail, HandlesUnknownIds) {
    BookRepository repository;

    EXPECT_FALSE(repository.findById(1).has_value());
    EXPECT_FALSE(repository.update(makeBook(99, "Missing", 100.0)));
    EXPECT_FALSE(repository.remove(99));
}

TEST(BookRepositoryTest_Throw, RejectsNullAndDuplicateBooks) {
    BookRepository repository;
    repository.add(makeBook(1, "The Hobbit", 500.0));

    EXPECT_THROW(repository.add(nullptr), std::invalid_argument);
    EXPECT_THROW(repository.add(makeBook(1, "Duplicate", 100.0)), std::invalid_argument);
    EXPECT_THROW(repository.update(nullptr), std::invalid_argument);
    EXPECT_EQ(repository.findById(1)->title, "The Hobbit");
}

}
}
