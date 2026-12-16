#include "services/BookCommandService.hpp"

#include <memory>
#include <stdexcept>
#include <string>

#include <gtest/gtest.h>

#include "common/Attributes.hpp"
#include "criteria/TitleCriteria.hpp"
#include "factories/BookRegistry.hpp"
#include "models/ElectronicBook.hpp"
#include "models/PaperBook.hpp"
#include "repositories/AuthorRepository.hpp"
#include "repositories/BookRepository.hpp"
#include "repositories/OrderRepository.hpp"

namespace bookstore::services {
namespace {

struct BookCommandServiceEnv {
    BookCommandServiceEnv() {
        bookRegistry.registerBookType(
            std::string(models::PaperBook::kTypeName), [](const common::Attributes& attributes) {
                return std::make_unique<models::PaperBook>(models::PaperBook::fromAttributes(attributes));
            });
        bookRegistry.registerBookType(
            std::string(models::ElectronicBook::kTypeName), [](const common::Attributes& attributes) {
                return std::make_unique<models::ElectronicBook>(models::ElectronicBook::fromAttributes(attributes));
            });
        authors.add(models::Author(1, "J.R.R.", "Tolkien", "UK"));
        authors.add(models::Author(2, "Robert", "Martin", "USA"));
    }

    static common::Attributes makePaperAttributes(int id, int authorId, const std::string& title, double price) {
        common::Attributes attributes;
        attributes.set("id", id);
        attributes.set("isbn", std::string("ISBN-") + std::to_string(id));
        attributes.set("title", title);
        attributes.set("authorId", authorId);
        attributes.set("price", price);
        attributes.set("pageCount", 150);
        attributes.set("coverType", std::string("Soft"));
        return attributes;
    }

    repositories::BookRepository bookRepository;
    repositories::AuthorRepository authors;
    repositories::OrderRepository orders;
    factories::BookRegistry bookRegistry;
    BookCommandService service{bookRepository, bookRegistry, authors, orders};
};

TEST(BookCommandServiceTest, AddsUpdatesAndRemovesBookWithoutChangingType) {
    BookCommandServiceEnv env;
    env.service.addBook("paper", BookCommandServiceEnv::makePaperAttributes(1, 1, "Initial", 100.0));

    EXPECT_TRUE(env.service.updateBook(1, "paper", BookCommandServiceEnv::makePaperAttributes(1, 2, "Updated", 180.0)));
    const auto stored = env.bookRepository.findById(1);
    ASSERT_TRUE(stored.has_value());
    EXPECT_EQ(stored->title, "Updated");
    EXPECT_EQ(stored->authorId, 2);
    EXPECT_DOUBLE_EQ(stored->price, 180.0);

    EXPECT_TRUE(env.service.removeBook(1));
    EXPECT_TRUE(env.bookRepository.findAll().empty());
}

TEST(BookCommandServiceTest, RemovesOnlyBooksMatchingCriteria) {
    BookCommandServiceEnv env;
    env.service.addBook("paper", BookCommandServiceEnv::makePaperAttributes(1, 1, "Clean Code", 500.0));
    env.service.addBook("paper", BookCommandServiceEnv::makePaperAttributes(2, 1, "Clean Architecture", 700.0));
    env.service.addBook("paper", BookCommandServiceEnv::makePaperAttributes(3, 1, "The Hobbit", 400.0));

    const criteria::TitleCriteria criterion("Clean");
    const std::size_t removed = env.service.removeBooksByCriteria(criterion);

    EXPECT_EQ(removed, 2U);
    ASSERT_EQ(env.bookRepository.findAll().size(), 1U);
    EXPECT_TRUE(env.bookRepository.findById(3).has_value());
}

TEST(BookCommandServiceTest_Fail, ReturnsFalseForUnknownBookAndZeroForNoMatches) {
    BookCommandServiceEnv env;
    env.service.addBook("paper", BookCommandServiceEnv::makePaperAttributes(1, 1, "The Hobbit", 400.0));

    EXPECT_FALSE(
        env.service.updateBook(99, "paper", BookCommandServiceEnv::makePaperAttributes(99, 1, "Missing", 100.0)));
    EXPECT_FALSE(env.service.removeBook(99));
    EXPECT_EQ(env.service.removeBooksByCriteria(criteria::TitleCriteria("Unknown")), 0U);
}

TEST(BookCommandServiceTest_Throw, RejectsTypeChangeAndUnknownAuthor) {
    BookCommandServiceEnv env;
    env.service.addBook("paper", BookCommandServiceEnv::makePaperAttributes(1, 1, "The Hobbit", 400.0));

    common::Attributes electronicAttributes = BookCommandServiceEnv::makePaperAttributes(1, 1, "The Hobbit", 400.0);
    electronicAttributes.set("fileFormat", std::string("PDF"));
    electronicAttributes.set("fileSizeMb", 10.0);

    EXPECT_THROW(env.service.updateBook(1, "electronic", electronicAttributes), std::invalid_argument);
    EXPECT_THROW(env.service.addBook("paper", BookCommandServiceEnv::makePaperAttributes(2, 99, "Orphan", 100.0)),
        std::invalid_argument);
    EXPECT_EQ(env.bookRepository.findById(1)->bookType, "paper");
}

TEST(BookCommandServiceTest_Throw, ProtectsBooksWithOrdersFromRemovalAtomically) {
    BookCommandServiceEnv env;
    env.service.addBook("paper", BookCommandServiceEnv::makePaperAttributes(1, 1, "Ordered", 100.0));
    env.service.addBook("paper", BookCommandServiceEnv::makePaperAttributes(2, 1, "Ordered", 100.0));
    env.orders.add(models::Order(1, 2, 1, 100.0));

    EXPECT_THROW(env.service.removeBook(2), std::domain_error);
    EXPECT_THROW(env.service.removeBooksByCriteria(criteria::TitleCriteria("Ordered")), std::domain_error);

    EXPECT_EQ(env.bookRepository.findAll().size(), 2U);
}

}
}
