#include "services/BookCommandService.hpp"

#include <memory>
#include <stdexcept>
#include <string>

#include <gtest/gtest.h>

#include "criteria/TitleCriteria.hpp"
#include "factories/BookRegistry.hpp"
#include "factories/CriteriaRegistry.hpp"
#include "models/ElectronicBook.hpp"
#include "models/PaperBook.hpp"
#include "repositories/BookRepository.hpp"

namespace bookstore::services {
namespace {

struct BookCommandServiceEnv {
    BookCommandServiceEnv() {
        bookRegistry.registerBookType("paper", [](const factories::BookData& data) {
            return std::make_unique<models::PaperBook>(
                data.id, data.isbn, data.title, data.authorId, data.price, data.pageCount, data.coverType);
        });
        bookRegistry.registerBookType("electronic", [](const factories::BookData& data) {
            return std::make_unique<models::ElectronicBook>(
                data.id, data.isbn, data.title, data.authorId, data.price, data.fileFormat, data.fileSizeMb);
        });
        criteriaRegistry.registerCriteria(
            "title", [](const std::string& value) { return std::make_unique<criteria::TitleCriteria>(value); });
    }

    static factories::BookData makePaperData(int id, const std::string& title, double price) {
        factories::BookData data{};
        data.id = id;
        data.isbn = "ISBN-" + std::to_string(id);
        data.title = title;
        data.authorId = 1;
        data.price = price;
        data.pageCount = 150;
        data.coverType = "Soft";
        return data;
    }

    repositories::BookRepository bookRepository;
    factories::BookRegistry bookRegistry;
    factories::CriteriaRegistry criteriaRegistry;
    BookCommandService service{bookRepository, bookRegistry, criteriaRegistry};
};

TEST(BookCommandServiceTest, AddsUpdatesAndRemovesBook) {
    BookCommandServiceEnv env;
    env.service.addBook("paper", BookCommandServiceEnv::makePaperData(1, "Initial Title", 100.0));

    EXPECT_TRUE(env.service.updateBook("paper", BookCommandServiceEnv::makePaperData(1, "Updated Title", 180.0)));
    const models::Book* stored = env.bookRepository.findById(1);
    ASSERT_NE(stored, nullptr);
    EXPECT_EQ(stored->getTitle(), "Updated Title");
    EXPECT_DOUBLE_EQ(stored->getPrice(), 180.0);

    EXPECT_TRUE(env.service.removeBook(1));
    EXPECT_TRUE(env.bookRepository.findAll().empty());
}

TEST(BookCommandServiceTest, RemovesOnlyBooksMatchingCriteria) {
    BookCommandServiceEnv env;
    env.service.addBook("paper", BookCommandServiceEnv::makePaperData(1, "Clean Code", 500.0));
    env.service.addBook("paper", BookCommandServiceEnv::makePaperData(2, "Clean Architecture", 700.0));
    env.service.addBook("paper", BookCommandServiceEnv::makePaperData(3, "The Hobbit", 400.0));

    const std::size_t removed = env.service.removeBooksByCriteria("title", "Clean");

    EXPECT_EQ(removed, 2U);
    ASSERT_EQ(env.bookRepository.findAll().size(), 1U);
    EXPECT_NE(env.bookRepository.findById(3), nullptr);
}

TEST(BookCommandServiceTest_Fail, ReturnsFalseForUnknownBookAndZeroForNoMatches) {
    BookCommandServiceEnv env;
    env.service.addBook("paper", BookCommandServiceEnv::makePaperData(1, "The Hobbit", 400.0));

    EXPECT_FALSE(env.service.updateBook("paper", BookCommandServiceEnv::makePaperData(99, "Missing", 100.0)));
    EXPECT_FALSE(env.service.removeBook(99));
    EXPECT_EQ(env.service.removeBooksByCriteria("title", "Unknown"), 0U);
}

TEST(BookCommandServiceTest_Throw, PropagatesRegistryAndValidationErrors) {
    BookCommandServiceEnv env;
    env.service.addBook("paper", BookCommandServiceEnv::makePaperData(1, "The Hobbit", 400.0));

    EXPECT_THROW(env.service.addBook("paper", BookCommandServiceEnv::makePaperData(1, "Duplicate", 100.0)),
        std::invalid_argument);
    EXPECT_THROW(
        env.service.addBook("unknown", BookCommandServiceEnv::makePaperData(2, "Book", 100.0)), std::invalid_argument);
    EXPECT_THROW(
        env.service.addBook("paper", BookCommandServiceEnv::makePaperData(2, "", 100.0)), std::invalid_argument);
}

}
}
