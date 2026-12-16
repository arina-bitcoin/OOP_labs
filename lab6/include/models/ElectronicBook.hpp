#pragma once

#include "common/Attributes.hpp"
#include "models/Book.hpp"

#include <string>
#include <string_view>

namespace bookstore::models {

class ElectronicBook : public Book {
public:
    static constexpr std::string_view kTypeName = "electronic";

private:
    const std::string fileFormat_;
    const double fileSizeMb_;

public:
    ElectronicBook(int id,
        std::string isbn,
        std::string title,
        int authorId,
        double price,
        std::string fileFormat,
        double fileSizeMb);

    static ElectronicBook fromAttributes(const common::Attributes& attributes);

    const std::string& getFileFormat() const noexcept;
    double getFileSizeMb() const noexcept;

    common::Attributes attributes() const override;
    std::string getBookType() const override;
};

}
