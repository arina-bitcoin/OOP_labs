#include "ui/ConsoleBookPrinter.hpp"

#include <sstream>
#include <string>

namespace bookstore::ui {

std::string ConsoleBookPrinter::format(const models::BookInfo& book) const {
    std::ostringstream out;
    out << "ID: " << book.id << '\n'
        << "ISBN: " << book.isbn << '\n'
        << "Title: " << book.title << '\n'
        << "Author ID: " << book.authorId << '\n';

    if (!book.authorName.empty()) {
        out << "Author: " << book.authorName << '\n';
    }

    out << "Price: " << book.price << '\n' << "Type: " << book.bookType << '\n';

    for (const auto& [key, value] : book.attributes.entries()) {
        if (key != "id" && key != "isbn" && key != "title" && key != "authorId" && key != "price" && key != "bookType")
        {
            out << key << ": " << value << '\n';
        }
    }

    return out.str();
}

}
