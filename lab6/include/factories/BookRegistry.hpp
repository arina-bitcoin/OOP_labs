#pragma once

#include "models/Book.hpp"

#include <functional>
#include <map>
#include <memory>
#include <string>

namespace bookstore::factories {

struct BookData {
    int id{0};
    std::string isbn;
    std::string title;
    int authorId{0};
    double price{0.0};

    int pageCount{0};
    std::string coverType;

    std::string fileFormat;
    double fileSizeMb{0.0};
};

class BookRegistry {
public:
    using BookCreator = std::function<std::unique_ptr<models::Book>(const BookData&)>;

private:
    std::map<std::string, BookCreator> creators_;

public:
    void registerBookType(std::string type, BookCreator creator);

    std::unique_ptr<models::Book> create(const std::string& type, const BookData& data) const;
};

}
