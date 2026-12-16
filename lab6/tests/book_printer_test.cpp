#include "ui/ConsoleBookPrinter.hpp"

#include <string>

#include <gtest/gtest.h>

#include "models/BookInfo.hpp"
#include "ui/JsonBookPrinter.hpp"

namespace bookstore::ui {
namespace {

models::BookInfo makeBookInfo() {
    models::BookInfo info;
    info.id = 1;
    info.isbn = "ISBN-1";
    info.title = "The \"Hobbit\"";
    info.authorId = 7;
    info.authorName = "J.R.R. Tolkien";
    info.bookType = "audio";
    info.price = 300.0;
    info.attributes.set("id", 1);
    info.attributes.set("isbn", std::string("ISBN-1"));
    info.attributes.set("title", std::string("The \"Hobbit\""));
    info.attributes.set("authorId", 7);
    info.attributes.set("price", 300.0);
    info.attributes.set("bookType", std::string("audio"));
    info.attributes.set("durationMin", 540);
    return info;
}

TEST(BookPrinterTest, FormatsCustomBookTypeToConsoleTextWithoutDomainChanges) {
    const ConsoleBookPrinter printer;

    const std::string text = printer.format(makeBookInfo());

    EXPECT_NE(text.find("ID: 1\n"), std::string::npos);
    EXPECT_NE(text.find("Author: J.R.R. Tolkien\n"), std::string::npos);
    EXPECT_NE(text.find("Type: audio\n"), std::string::npos);
    EXPECT_NE(text.find("durationMin: 540\n"), std::string::npos);
}

TEST(BookPrinterTest, FormatsBookToJsonWithEscapedStrings) {
    const JsonBookPrinter printer;

    const std::string json = printer.format(makeBookInfo());

    EXPECT_NE(json.find("\"id\":1"), std::string::npos);
    EXPECT_NE(json.find("\"title\":\"The \\\"Hobbit\\\"\""), std::string::npos);
    EXPECT_NE(json.find("\"authorName\":\"J.R.R. Tolkien\""), std::string::npos);
    EXPECT_NE(json.find("\"durationMin\":\"540\""), std::string::npos);
    EXPECT_EQ(json.front(), '{');
    EXPECT_EQ(json.back(), '}');
}

}
}
