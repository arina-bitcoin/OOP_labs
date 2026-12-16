#include "repositories/OrderRepository.hpp"

#include <optional>
#include <stdexcept>
#include <vector>

#include <gtest/gtest.h>

#include "models/Order.hpp"

namespace bookstore::repositories {
namespace {

TEST(OrderRepositoryTest, AddsAndFindsOrderById) {
    OrderRepository repository;

    repository.add(models::Order(1, 10, 2, 300.0));

    const std::optional<models::Order> found = repository.findById(1);
    ASSERT_TRUE(found.has_value());
    EXPECT_EQ(found->getBookId(), 10);
    EXPECT_EQ(found->getQuantity(), 2);
    EXPECT_DOUBLE_EQ(found->getTotalPrice(), 600.0);
}

TEST(OrderRepositoryTest, ReturnsAllOrdersOrderedById) {
    OrderRepository repository;
    repository.add(models::Order(2, 20, 3, 200.0));
    repository.add(models::Order(1, 10, 1, 100.0));

    const std::vector<models::Order> orders = repository.findAll();

    ASSERT_EQ(orders.size(), 2U);
    EXPECT_EQ(orders[0].getId(), 1);
    EXPECT_EQ(orders[1].getId(), 2);
}

TEST(OrderRepositoryTest, FindsOrdersByBookId) {
    OrderRepository repository;
    repository.add(models::Order(1, 10, 1, 100.0));
    repository.add(models::Order(2, 20, 3, 200.0));
    repository.add(models::Order(3, 10, 2, 100.0));

    const std::vector<models::Order> orders = repository.findByBookId(10);

    ASSERT_EQ(orders.size(), 2U);
    EXPECT_EQ(orders[0].getId(), 1);
    EXPECT_EQ(orders[1].getId(), 3);
    EXPECT_TRUE(repository.findByBookId(99).empty());
}

TEST(OrderRepositoryTest, UpdatesAndRemovesOrder) {
    OrderRepository repository;
    repository.add(models::Order(1, 10, 2, 300.0));

    EXPECT_TRUE(repository.update(models::Order(1, 10, 5, 300.0)));
    EXPECT_EQ(repository.findById(1)->getQuantity(), 5);
    EXPECT_TRUE(repository.remove(1));
    EXPECT_TRUE(repository.findAll().empty());
}

TEST(OrderRepositoryTest_Fail, HandlesUnknownOrder) {
    OrderRepository repository;

    EXPECT_FALSE(repository.findById(7).has_value());
    EXPECT_FALSE(repository.update(models::Order(7, 10, 1, 100.0)));
    EXPECT_FALSE(repository.remove(7));
}

TEST(OrderRepositoryTest_Throw, RejectsDuplicateOrderId) {
    OrderRepository repository;
    repository.add(models::Order(1, 10, 2, 300.0));

    EXPECT_THROW(repository.add(models::Order(1, 20, 1, 50.0)), std::invalid_argument);
    EXPECT_EQ(repository.findAll().size(), 1U);
}

}
}
