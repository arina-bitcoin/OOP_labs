
#include <gtest/gtest.h>
#include <memory>

#include "Product.hpp"
#include "BinarySearchTree.hpp"
#include "Criterion.hpp"
#include "Selection.hpp"

class BinarySearchTreeTest : public ::testing::Test {
protected:
    BinarySearchTree tree;

    void SetUp() override {
        tree.insert(std::make_shared<Product>("Периферия", "Клавиатура", 1000));
        tree.insert(std::make_shared<Product>("Периферия", "Мышь", 500));
        tree.insert(std::make_shared<Product>("Электроника", "Монитор", 5000));
        tree.insert(std::make_shared<Product>("Аудио", "Наушники", 2000));
        tree.insert(std::make_shared<Product>("Аудио", "Колонки", 3000));
    }
};

TEST_F(BinarySearchTreeTest, SizeIsCorrect) {
    EXPECT_EQ(tree.size(), 5);
}

TEST_F(BinarySearchTreeTest, DuplicateIsRejected) {
    auto product = std::make_shared<Product>("Другая", "Другой товар", 1000);

    EXPECT_FALSE(tree.insert(product));
    EXPECT_EQ(tree.size(), 5);
}

TEST_F(BinarySearchTreeTest, FindExistingProduct) {
    Product key("Периферия", "Мышь", 500);

    auto found = tree.find(key).lock();

    ASSERT_NE(found, nullptr);
    EXPECT_EQ(found->getName(), "Мышь");
}

TEST_F(BinarySearchTreeTest, FindMissingProduct) {
    Product key("Другое", "Телефон", 7000);

    EXPECT_TRUE(tree.find(key).expired());
}

TEST_F(BinarySearchTreeTest, SelectProductsCheaperThan2500) {
    PriceLessCriterion criterion(2500);

    Selection result = tree.select(criterion);

    ASSERT_EQ(result.size(), 3);

    EXPECT_EQ(result[0].lock()->getName(), "Мышь");
    EXPECT_EQ(result[1].lock()->getName(), "Клавиатура");
    EXPECT_EQ(result[2].lock()->getName(), "Наушники");
}

TEST_F(BinarySearchTreeTest, SelectProductsMoreExpensiveThan2500) {
    PriceGreaterCriterion criterion(2500);

    Selection result = tree.select(criterion);

    ASSERT_EQ(result.size(), 2);

    EXPECT_EQ(result[0].lock()->getName(), "Колонки");
    EXPECT_EQ(result[1].lock()->getName(), "Монитор");
}

TEST_F(BinarySearchTreeTest, AllCriterionSelectsEverything) {
    AllCriterion criterion;

    Selection result = tree.select(criterion);

    EXPECT_EQ(result.size(), 5);
}

TEST_F(BinarySearchTreeTest, HeightIsCorrect) {
    EXPECT_EQ(tree.height(), 4);
}


TEST(ProductTest, AliveCounterReturnsToPreviousValue) {
    const std::size_t before = Product::getAlive();

    {
        BinarySearchTree tree;

        tree.insert(std::make_shared<Product>("Техника", "Мышь", 500));
        tree.insert(std::make_shared<Product>("Техника", "Клавиатура", 1000));
        tree.insert(std::make_shared<Product>("Аудио", "Наушники", 2000));

        EXPECT_EQ(Product::getAlive(), before + 3);
    }

    EXPECT_EQ(Product::getAlive(), before);
}

TEST(SelectionTest, WeakPointersExpireAfterTreeDestruction) {
    Selection selection;

    {
        BinarySearchTree tree;

        auto product = std::make_shared<Product>(
            "Техника", "Мышь", 500
        );

        tree.insert(product);

        AllCriterion criterion;
        selection = tree.select(criterion);

        EXPECT_FALSE(selection[0].expired());
    }

    EXPECT_TRUE(selection[0].expired());
}