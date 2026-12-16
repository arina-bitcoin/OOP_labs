#include "ui/JsonBookPrinter.hpp"

#include <sstream>
#include <string>

namespace bookstore::ui {
namespace {

std::string escapeJson(const std::string& value) {
    std::string result;
    result.reserve(value.size());

    for (const char ch : value) {
        switch (ch) {
            case '"':
                result += "\\\"";
                break;
            case '\\':
                result += "\\\\";
                break;
            case '\n':
                result += "\\n";
                break;
            case '\r':
                result += "\\r";
                break;
            case '\t':
                result += "\\t";
                break;
            default:
                result += ch;
        }
    }

    return result;
}

}

std::string JsonBookPrinter::format(const models::BookInfo& book) const {
    std::ostringstream out;
    out << "{\"id\":" << book.id << ",\"isbn\":\"" << escapeJson(book.isbn) << "\",\"title\":\""
        << escapeJson(book.title) << "\",\"authorId\":" << book.authorId << ",\"authorName\":\""
        << escapeJson(book.authorName) << "\",\"bookType\":\"" << escapeJson(book.bookType)
        << "\",\"price\":" << book.price << ",\"attributes\":{";

    bool first = true;
    for (const auto& [key, value] : book.attributes.entries()) {
        if (!first) {
            out << ',';
        }
        first = false;
        out << '\"' << escapeJson(key) << "\":\"" << escapeJson(value) << '\"';
    }

    out << "}}";
    return out.str();
}

}
