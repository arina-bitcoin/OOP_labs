#include "ui/ConsoleBookPrinter.hpp"

#include <sstream>
#include <string>

#include "models/Book.hpp"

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
        if (key != models::Book::kIdKey && key != models::Book::kIsbnKey && key != models::Book::kTitleKey &&
            key != models::Book::kAuthorIdKey && key != models::Book::kPriceKey && key != models::Book::kBookTypeKey)
        {
            out << key << ": " << value << '\n';
        }
    }

    return out.str();
}

}
