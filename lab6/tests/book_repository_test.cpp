#include "repositories/BookRepository.hpp"

#include <memory>
#include <stdexcept>
#include <vector>

#include <gtest/gtest.h>

#include "models/Book.hpp"
#include "models/PaperBook.hpp"

namespace bookstore::repositories {
namespace {

std::unique_ptr<models::Book> makeBook(int id, const std::string& title, double price) {
    return std::make_unique<models::PaperBook>(id, "ISBN-" + std::to_string(id), title, 1, price, 100, "Soft");
}

TEST(BookRepositoryTest, AddsAndFindsBookById) {
    BookRepository repository;

    repository.add(makeBook(1, "The Hobbit", 500.0));

    const models::Book* found = repository.findById(1);
    ASSERT_NE(found, nullptr);
    EXPECT_EQ(found->getId(), 1);
    EXPECT_EQ(found->getTitle(), "The Hobbit");
    EXPECT_DOUBLE_EQ(found->getPrice(), 500.0);
}

TEST(BookRepositoryTest, ReturnsAllBooksOrderedById) {
    BookRepository repository;
    repository.add(makeBook(3, "Third", 300.0));
    repository.add(makeBook(1, "First", 100.0));
    repository.add(makeBook(2, "Second", 200.0));

    const std::vector<const models::Book*> books = repository.findAll();

    ASSERT_EQ(books.size(), 3U);
    EXPECT_EQ(books[0]->getId(), 1);
    EXPECT_EQ(books[1]->getId(), 2);
    EXPECT_EQ(books[2]->getId(), 3);
}

TEST(BookRepositoryTest, UpdatesExistingBook) {
    BookRepository repository;
    repository.add(makeBook(1, "Old Title", 100.0));

    const bool updated = repository.update(makeBook(1, "New Title", 250.0));

    EXPECT_TRUE(updated);
    const models::Book* found = repository.findById(1);
    ASSERT_NE(found, nullptr);
    EXPECT_EQ(found->getTitle(), "New Title");
    EXPECT_DOUBLE_EQ(found->getPrice(), 250.0);
}

TEST(BookRepositoryTest, RemovesExistingBook) {
    BookRepository repository;
    repository.add(makeBook(1, "The Hobbit", 500.0));

    const bool removed = repository.remove(1);

    EXPECT_TRUE(removed);
    EXPECT_TRUE(repository.findAll().empty());
}

TEST(BookRepositoryTest_Fail, ReturnsNullptrAndEmptyListWhenEmpty) {
    const BookRepository repository;

    EXPECT_EQ(repository.findById(1), nullptr);
    EXPECT_TRUE(repository.findAll().empty());
}

TEST(BookRepositoryTest_Fail, ReturnsFalseWhenUpdatingOrRemovingUnknownId) {
    BookRepository repository;

    EXPECT_FALSE(repository.update(makeBook(99, "Missing", 100.0)));
    EXPECT_FALSE(repository.remove(99));
}

TEST(BookRepositoryTest_Throw, RejectsNullAndDuplicateBooks) {
    BookRepository repository;
    repository.add(makeBook(1, "The Hobbit", 500.0));

    EXPECT_THROW(repository.add(nullptr), std::invalid_argument);
    EXPECT_THROW(repository.add(makeBook(1, "Duplicate", 100.0)), std::invalid_argument);
    EXPECT_THROW(repository.update(nullptr), std::invalid_argument);
    EXPECT_EQ(repository.findById(1)->getTitle(), "The Hobbit");
}

}
}
