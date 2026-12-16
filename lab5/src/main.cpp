
#include <iostream>
#include <memory>

#include "Product.hpp"
#include "BinarySearchTree.hpp"
#include "Criterion.hpp"
#include "Selection.hpp"

int main() {
    BinarySearchTree tree;

    tree.insert(std::make_shared<Product>("Периферия", "Клавиатура", 1000));
    tree.insert(std::make_shared<Product>("Периферия", "Мышь", 500));
    tree.insert(std::make_shared<Product>("Электроника", "Монитор", 5000));
    tree.insert(std::make_shared<Product>("Аудио", "Наушники", 2000));
    tree.insert(std::make_shared<Product>("Аудио", "Колонки", 3000));

    std::cout << "Размер дерева: " << tree.size() << '\n';
    std::cout << "Высота дерева: " << tree.height() << "\n\n";

    PriceLessCriterion criterion(2500);

    Selection result = tree.select(criterion);

    std::cout << "Товары дешевле 2500:\n";
    result.print();

    return 0;
}
