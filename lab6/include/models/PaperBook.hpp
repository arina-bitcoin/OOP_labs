#pragma once

#include "common/Attributes.hpp"
#include "models/Book.hpp"

#include <string>
#include <string_view>

namespace bookstore::models {

class PaperBook : public Book {
public:
    static constexpr std::string_view kTypeName = "paper";

private:
    const int pageCount_;
    const std::string coverType_;

public:
    PaperBook(
        int id, std::string isbn, std::string title, int authorId, double price, int pageCount, std::string coverType);

    static PaperBook fromAttributes(const common::Attributes& attributes);

    int getPageCount() const noexcept;
    const std::string& getCoverType() const noexcept;

    common::Attributes attributes() const override;
    std::string getBookType() const override;
};

}
