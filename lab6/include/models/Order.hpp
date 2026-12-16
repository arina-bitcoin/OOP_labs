#pragma once

namespace bookstore::models {

class Order {
private:
    int id_{0};
    int bookId_{0};
    int quantity_{0};
    double unitPrice_{0.0};

public:
    Order(int id, int bookId, int quantity, double unitPrice);

    int getId() const noexcept;
    int getBookId() const noexcept;
    int getQuantity() const noexcept;
    double getUnitPrice() const noexcept;
    double getTotalPrice() const noexcept;

    void setQuantity(int quantity);
};

}
