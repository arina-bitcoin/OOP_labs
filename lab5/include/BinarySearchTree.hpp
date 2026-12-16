#pragma once

#include <memory>
#include <cstdint>

#include "Product.hpp"
#include "Criterion.hpp"
#include "Selection.hpp"

class BinarySearchTree {
private:
    struct Node {
        std::shared_ptr<Product> product_;
        std::unique_ptr<Node> left_;
        std::unique_ptr<Node> right_;

        explicit Node(std::shared_ptr<Product> product);
    };

    std::unique_ptr<Node> root_;
    std::size_t size_ = 0;

    static bool insert(
        std::unique_ptr<Node>& node,
        std::shared_ptr<Product> data
    );
    void swapTree(BinarySearchTree& other) noexcept;
    static std::size_t heightOf(const Node *node);
    static void collect(
        const Node* node,
        const Criterion& criterion,
        Selection& result
    );


public:
    BinarySearchTree() = default;
    BinarySearchTree(const BinarySearchTree&) = delete;
    BinarySearchTree& operator=(const BinarySearchTree&) = delete;
    BinarySearchTree(BinarySearchTree&&) noexcept;
    BinarySearchTree& operator=(BinarySearchTree&&) noexcept;
    ~BinarySearchTree() = default;

    bool insert(std::shared_ptr<Product> product);
    std::weak_ptr<Product> find(const Product& key) const;
    bool erase(const Product& key);

    Selection select(const Criterion& criterion) const;

    std::size_t size() const { return size_; }
    std::size_t height() const;
};
