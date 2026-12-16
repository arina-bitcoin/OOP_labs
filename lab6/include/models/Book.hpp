#pragma once

#include "common/Attributes.hpp"

#include <string>

namespace bookstore::models {

class Book {
public:
    inline static const std::string kIdKey = "id";
    inline static const std::string kIsbnKey = "isbn";
    inline static const std::string kTitleKey = "title";
    inline static const std::string kAuthorIdKey = "authorId";
    inline static const std::string kPriceKey = "price";
    inline static const std::string kBookTypeKey = "bookType";

protected:
    const int id_;
    const std::string title_;
    const std::string isbn_;
    const int authorId_;
    const double price_;

public:
    Book(int id, std::string isbn, std::string title, int authorId, double price);
    virtual ~Book() = default;

    int getId() const noexcept;
    const std::string& getTitle() const noexcept;
    const std::string& getIsbn() const noexcept;
    int getAuthorId() const noexcept;
    double getPrice() const noexcept;

    virtual common::Attributes attributes() const;
    virtual std::string getBookType() const = 0;
};

}
