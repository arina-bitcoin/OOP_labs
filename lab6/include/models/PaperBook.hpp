#pragma once

#include "models/Book.hpp"

#include <string>

namespace bookstore::models {

class PaperBook : public Book {
private:
    int pageCount_;
    std::string coverType_;

public:
    PaperBook(
        int id, std::string isbn, std::string title, int authorId, double price, int pageCount, std::string coverType);

    int getPageCount() const noexcept;
    const std::string& getCoverType() const noexcept;

    std::string getBookType() const override;
    void displayInfo() const override;
};

}
