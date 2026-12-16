#include "services/AuthorCommandService.hpp"

#include <memory>
#include <stdexcept>

#include <gtest/gtest.h>

#include "models/Author.hpp"
#include "models/Order.hpp"
#include "models/PaperBook.hpp"
#include "repositories/AuthorRepository.hpp"
#include "repositories/BookRepository.hpp"
#include "repositories/OrderRepository.hpp"
#include "services/AuthorQueryService.hpp"
#include "services/OrderCommandService.hpp"
#include "services/OrderQueryService.hpp"

namespace bookstore::services {
namespace {

struct CatalogEnv {
    CatalogEnv() {
        authors.add(models::Author(1, "J.R.R.", "Tolkien", "UK"));
        books.add(std::make_unique<models::PaperBook>(10, "ISBN-10", "The Hobbit", 1, 250.0, 300, "Hardcover"));
    }

    repositories::AuthorRepository authors;
    repositories::BookRepository books;
    repositories::OrderRepository orders;
    AuthorCommandService authorCommands{authors, books};
    AuthorQueryService authorQueries{authors};
    OrderCommandService orderCommands{orders, books};
    OrderQueryService orderQueries{orders};
};

TEST(AuthorCommandServiceTest, AddsUpdatesAndRemovesAuthorWithoutBooks) {
    CatalogEnv env;

    env.authorCommands.addAuthor(models::Author(2, "Robert", "Martin", "USA"));
    EXPECT_TRUE(env.authorCommands.updateAuthor(models::Author(2, "Uncle", "Bob", "USA")));
    EXPECT_EQ(env.authorQueries.getAuthorById(2)->getFullName(), "Uncle Bob");
    EXPECT_TRUE(env.authorCommands.removeAuthor(2));
    EXPECT_EQ(env.authorQueries.getAllAuthors().size(), 1U);
}

TEST(AuthorCommandServiceTest_Throw, RejectsRemovingAuthorWithBooks) {
    CatalogEnv env;

    EXPECT_THROW(env.authorCommands.removeAuthor(1), std::domain_error);
    EXPECT_TRUE(env.authorQueries.getAuthorById(1).has_value());
}

TEST(OrderCommandServiceTest, CreatesOrderWithBookPriceAndUpdatesQuantity) {
    CatalogEnv env;

    env.orderCommands.addOrder(1, 10, 2);

    const auto order = env.orderQueries.getOrderById(1);
    ASSERT_TRUE(order.has_value());
    EXPECT_DOUBLE_EQ(order->getUnitPrice(), 250.0);
    EXPECT_DOUBLE_EQ(order->getTotalPrice(), 500.0);

    EXPECT_TRUE(env.orderCommands.updateOrderQuantity(1, 4));
    EXPECT_DOUBLE_EQ(env.orderQueries.getOrderById(1)->getTotalPrice(), 1000.0);
    EXPECT_EQ(env.orderQueries.getOrdersByBookId(10).size(), 1U);

    EXPECT_TRUE(env.orderCommands.removeOrder(1));
    EXPECT_FALSE(env.orderQueries.getOrderById(1).has_value());
}

TEST(OrderCommandServiceTest_Fail, ReturnsFalseForUnknownOrder) {
    CatalogEnv env;

    EXPECT_FALSE(env.orderCommands.updateOrderQuantity(99, 3));
    EXPECT_FALSE(env.orderCommands.removeOrder(99));
}

TEST(OrderCommandServiceTest_Throw, RejectsOrderForUnknownBookAndInvalidQuantity) {
    CatalogEnv env;

    EXPECT_THROW(env.orderCommands.addOrder(1, 999, 1), std::invalid_argument);
    EXPECT_THROW(env.orderCommands.addOrder(1, 10, 0), std::invalid_argument);
    EXPECT_TRUE(env.orderQueries.getAllOrders().empty());
}

}
}
