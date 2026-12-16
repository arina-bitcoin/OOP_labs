#include "services/BookQueryService.hpp"

#include <memory>
#include <string>
#include <vector>

#include <gtest/gtest.h>

#include "criteria/IsbnCriteria.hpp"
#include "criteria/TitleCriteria.hpp"
#include "factories/BookRegistry.hpp"
#include "factories/CriteriaRegistry.hpp"
#include "models/Book.hpp"
#include "models/PaperBook.hpp"
#include "repositories/BookRepository.hpp"

namespace bookstore::services {
namespace {

struct BookQueryServiceEnv {
    BookQueryServiceEnv() {
        criteriaRegistry.registerCriteria(
            "isbn", [](const std::string& value) { return std::make_unique<criteria::IsbnCriteria>(value); });
        criteriaRegistry.registerCriteria(
            "title", [](const std::string& value) { return std::make_unique<criteria::TitleCriteria>(value); });
    }

    void addBook(int id, const std::string& title, double price) {
        bookRepository.add(
            std::make_unique<models::PaperBook>(id, "ISBN-" + std::to_string(id), title, 1, price, 100, "Soft"));
    }

    repositories::BookRepository bookRepository;
    factories::CriteriaRegistry criteriaRegistry;
    BookQueryService service{bookRepository, criteriaRegistry};
};

TEST(BookQueryServiceTest, FindsCountsAndListsBooks) {
    BookQueryServiceEnv env;
    env.addBook(1, "Clean Code", 500.0);
    env.addBook(2, "Clean Architecture", 700.0);
    env.addBook(3, "The Hobbit", 400.0);

    const std::vector<const models::Book*> cleanBooks = env.service.findBooks("title", "Clean");
    const std::vector<const models::Book*> byIsbn = env.service.findBooks("isbn", "ISBN-3");

    EXPECT_EQ(cleanBooks.size(), 2U);
    EXPECT_EQ(env.service.countBooks("title", "Clean"), 2U);
    EXPECT_EQ(env.service.countBooks("isbn", "ISBN-3"), 1U);
    ASSERT_EQ(byIsbn.size(), 1U);
    EXPECT_EQ(byIsbn[0]->getId(), 3);
    EXPECT_EQ(env.service.getAllBooks().size(), 3U);
}

TEST(BookQueryServiceTest, CalculatesTotalAndAveragePrice) {
    BookQueryServiceEnv env;
    env.addBook(1, "First", 100.0);
    env.addBook(2, "Second", 200.0);
    env.addBook(3, "Third", 450.0);

    EXPECT_DOUBLE_EQ(env.service.calculateTotalPrice(), 750.0);
    EXPECT_DOUBLE_EQ(env.service.calculateAveragePrice(), 250.0);
}

TEST(BookQueryServiceTest, ReturnsTopBooksSortedByDescendingPrice) {
    BookQueryServiceEnv env;
    env.addBook(1, "Cheap", 100.0);
    env.addBook(2, "Expensive", 900.0);
    env.addBook(3, "Medium", 500.0);

    const std::vector<const models::Book*> topTwo = env.service.getTopNByPrice(2);
    const std::vector<const models::Book*> topAll = env.service.getTopNByPrice(10);

    ASSERT_EQ(topTwo.size(), 2U);
    EXPECT_EQ(topTwo[0]->getId(), 2);
    EXPECT_EQ(topTwo[1]->getId(), 3);
    EXPECT_EQ(topAll.size(), 3U);
    EXPECT_TRUE(env.service.getTopNByPrice(0).empty());
}

TEST(BookQueryServiceTest_Fail, ReturnsEmptyResultsAndZeroStatsWhenRepositoryIsEmpty) {
    const BookQueryServiceEnv env;

    EXPECT_TRUE(env.service.findBooks("title", "Anything").empty());
    EXPECT_EQ(env.service.countBooks("title", "Anything"), 0U);
    EXPECT_TRUE(env.service.getAllBooks().empty());
    EXPECT_DOUBLE_EQ(env.service.calculateTotalPrice(), 0.0);
    EXPECT_DOUBLE_EQ(env.service.calculateAveragePrice(), 0.0);
    EXPECT_TRUE(env.service.getTopNByPrice(5).empty());
}

}
}
