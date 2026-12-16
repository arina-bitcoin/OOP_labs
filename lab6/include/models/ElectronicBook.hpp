#pragma once

#include "models/Book.hpp"

#include <string>

namespace bookstore::models {

class ElectronicBook : public Book {
private:
    std::string fileFormat_;
    double fileSizeMb_;

public:
    ElectronicBook(int id,
        std::string isbn,
        std::string title,
        int authorId,
        double price,
        std::string fileFormat,
        double fileSizeMb);

    const std::string& getFileFormat() const noexcept;
    double getFileSizeMb() const noexcept;

    std::string getBookType() const override;
    void displayInfo() const override;
};

}
