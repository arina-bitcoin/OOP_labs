#pragma once

#include <string>

namespace bookstore::models {

class Book {
protected:
    int id_;
    std::string title_;
    std::string isbn_;
    int authorId_;
    double price_;

public:
    Book(int id, std::string isbn, std::string title, int authorId, double price);
    virtual ~Book() = default;

    int getId() const noexcept;
    const std::string& getTitle() const noexcept;
    const std::string& getIsbn() const noexcept;
    int getAuthorId() const noexcept;
    double getPrice() const noexcept;

    void setTitle(std::string title);
    void setPrice(double price);

    virtual std::string getBookType() const = 0;
    virtual void displayInfo() const = 0;
};

}
