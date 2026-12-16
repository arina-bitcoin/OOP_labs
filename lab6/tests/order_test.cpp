#include "models/Order.hpp"

#include <limits>
#include <stdexcept>

#include <gtest/gtest.h>

namespace bookstore::models {
namespace {

TEST(OrderTest, StoresFieldsAndCalculatesTotalPrice) {
    const Order order(1, 42, 3, 250.5);

    EXPECT_EQ(order.getId(), 1);
    EXPECT_EQ(order.getBookId(), 42);
    EXPECT_EQ(order.getQuantity(), 3);
    EXPECT_DOUBLE_EQ(order.getUnitPrice(), 250.5);
    EXPECT_DOUBLE_EQ(order.getTotalPrice(), 751.5);
}

TEST(OrderTest, UpdatesQuantityAndTotalPrice) {
    Order order(1, 42, 2, 100.0);

    order.setQuantity(5);

    EXPECT_EQ(order.getQuantity(), 5);
    EXPECT_DOUBLE_EQ(order.getTotalPrice(), 500.0);
}

TEST(OrderTest_Throw, RejectsInvalidConstructorArguments) {
    EXPECT_THROW(Order(-1, 1, 1, 10.0), std::invalid_argument);
    EXPECT_THROW(Order(1, -1, 1, 10.0), std::invalid_argument);
    EXPECT_THROW(Order(1, 1, 0, 10.0), std::invalid_argument);
    EXPECT_THROW(Order(1, 1, -2, 10.0), std::invalid_argument);
    EXPECT_THROW(Order(1, 1, 1, -0.5), std::invalid_argument);
    EXPECT_THROW(Order(1, 1, 1, std::numeric_limits<double>::infinity()), std::invalid_argument);
}

TEST(OrderTest_Throw, RejectsNonPositiveQuantityUpdate) {
    Order order(1, 1, 2, 10.0);

    EXPECT_THROW(order.setQuantity(0), std::invalid_argument);
    EXPECT_THROW(order.setQuantity(-3), std::invalid_argument);
    EXPECT_EQ(order.getQuantity(), 2);
}

}
}
