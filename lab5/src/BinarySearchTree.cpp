#include "BinarySearchTree.hpp"

#include <utility>
#include <cstddef>

BinarySearchTree::Node::Node(std::shared_ptr<Product> product)
    : product_(std::move(product)) {}

void BinarySearchTree::swapTree(BinarySearchTree& other) noexcept {
    std::swap(root_, other.root_);
    std::swap(size_, other.size_);
}

BinarySearchTree::BinarySearchTree(BinarySearchTree&& other) noexcept
    : BinarySearchTree() {
    swapTree(other);
}

BinarySearchTree& BinarySearchTree::operator=(BinarySearchTree&& other) noexcept {
    if (this != &other) {
        BinarySearchTree temp(std::move(other));
        swapTree(temp);
    }
    return *this;
}

bool BinarySearchTree::insert(
    std::unique_ptr<Node>& node,
    std::shared_ptr<Product> data
) {
    if (!data) {
        return false;
    }
    if (!node) {
        node = std::make_unique<Node>(std::move(data));
        return true;
    }
    if (*data < *node->product_) {
        return insert(node->left_, std::move(data));
    }
    if (*node->product_ < *data) {
        return insert(node->right_, std::move(data));
    }
    return false;
}

bool BinarySearchTree::insert(std::shared_ptr<Product> data) {
    if (!data) {
        return false;
    }
    if (insert(root_, std::move(data))) {
        ++size_;
        return true;
    }
    return false;
}

std::weak_ptr<Product> BinarySearchTree::find(const Product& key) const {
    const Node* current = root_.get();

    while (current) {
        if (key < *current->product_) {
            current = current->left_.get();
        }
        else if (*current->product_ < key) {
            current = current->right_.get();
        }
        else {
            return current->product_;
        }
    }

    return {};
}

bool BinarySearchTree::erase(const Product& key) {
    std::unique_ptr<Node>* current = &root_;

    while (*current) {
        if (key < *(*current)->product_) {
            current = &((*current)->left_);
        } else if (*(*current)->product_ < key) {
            current = &((*current)->right_);
        } else {
            break;
        }
    }

    if (!*current) {
        return false;
    }
    Node& node = **current;
    if (!node.left_) {
        *current = std::move(node.right_);
    } else if (!node.right_) {
        *current = std::move(node.left_);
    } else {
        std::unique_ptr<Node>* successorLink = &node.right_;

        while ((*successorLink)->left_) {
            successorLink = &((*successorLink)->left_);
        }
        node.product_ = std::move((*successorLink)->product_);
        auto successorRight = std::move((*successorLink)->right_);
        *successorLink = std::move(successorRight);
    }
    --size_;
    return true;
}


std::size_t BinarySearchTree::height() const { return heightOf(root_.get()); }

std::size_t BinarySearchTree::heightOf(const Node *node) {
    if (node == nullptr)
        return 0;

    const std::size_t left = heightOf(node->left_.get());
    const std::size_t right = heightOf(node->right_.get());
    return 1 + (left > right ? left : right);
}

Selection BinarySearchTree::select(const Criterion& criterion) const {
    Selection result;
    collect(root_.get(), criterion, result);
    return result;
}

void BinarySearchTree::collect(
    const Node* node,
    const Criterion& criterion,
    Selection& result
) {
    if (node == nullptr) {
        return;
    }

    collect(node->left_.get(), criterion, result);
    if (node->product_ && criterion.check(*node->product_)) {
        result.add(node->product_);
    }
    collect(node->right_.get(), criterion, result);
}
