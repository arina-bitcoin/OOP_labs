#include "models/Book.hpp"

#include <limits>
#include <memory>
#include <stdexcept>
#include <string>

#include <gtest/gtest.h>

#include "common/Attributes.hpp"
#include "models/ElectronicBook.hpp"
#include "models/PaperBook.hpp"

namespace bookstore::models {
namespace {

TEST(BookTest, CreatesPaperBookFromAttributes) {
    common::Attributes attributes;
    attributes.set("id", 1);
    attributes.set("isbn", std::string("ISBN-1"));
    attributes.set("title", std::string("The Hobbit"));
    attributes.set("authorId", 10);
    attributes.set("price", 499.99);
    attributes.set("pageCount", 310);
    attributes.set("coverType", std::string("Hardcover"));

    const PaperBook book = PaperBook::fromAttributes(attributes);

    EXPECT_EQ(book.getId(), 1);
    EXPECT_EQ(book.getIsbn(), "ISBN-1");
    EXPECT_EQ(book.getTitle(), "The Hobbit");
    EXPECT_EQ(book.getAuthorId(), 10);
    EXPECT_DOUBLE_EQ(book.getPrice(), 499.99);
    EXPECT_EQ(book.attributes().getInt("pageCount"), 310);
    EXPECT_EQ(book.attributes().getString("coverType"), "Hardcover");
    EXPECT_EQ(book.getBookType(), PaperBook::kTypeName);
}

TEST(BookTest, CreatesElectronicBookFromAttributes) {
    common::Attributes attributes;
    attributes.set("id", 2);
    attributes.set("isbn", std::string("ISBN-2"));
    attributes.set("title", std::string("Clean Code"));
    attributes.set("authorId", 20);
    attributes.set("price", 799.5);
    attributes.set("fileFormat", std::string("EPUB"));
    attributes.set("fileSizeMb", 4.25);

    const ElectronicBook book = ElectronicBook::fromAttributes(attributes);

    EXPECT_EQ(book.attributes().getString("fileFormat"), "EPUB");
    EXPECT_DOUBLE_EQ(book.attributes().getDouble("fileSizeMb"), 4.25);
    EXPECT_EQ(book.getBookType(), ElectronicBook::kTypeName);
}

TEST(BookTest, ExposesAllFieldsThroughPolymorphicAttributes) {
    const std::unique_ptr<Book> paper =
        std::make_unique<PaperBook>(1, "ISBN-1", "The Hobbit", 7, 300.0, 250, "Hardcover");
    const std::unique_ptr<Book> electronic =
        std::make_unique<ElectronicBook>(2, "ISBN-2", "Clean Code", 8, 600.0, "PDF", 12.5);

    const common::Attributes paperAttrs = paper->attributes();
    const common::Attributes electronicAttrs = electronic->attributes();

    EXPECT_EQ(paperAttrs.getInt("id"), 1);
    EXPECT_EQ(paperAttrs.getInt("pageCount"), 250);
    EXPECT_EQ(paperAttrs.getString("coverType"), "Hardcover");
    EXPECT_EQ(paperAttrs.getString("bookType"), "paper");

    EXPECT_EQ(electronicAttrs.getString("fileFormat"), "PDF");
    EXPECT_DOUBLE_EQ(electronicAttrs.getDouble("fileSizeMb"), 12.5);
    EXPECT_EQ(electronicAttrs.getString("bookType"), "electronic");
}

TEST(BookTest_Throw, RejectsInvalidBookFields) {
    EXPECT_THROW(PaperBook(-1, "ISBN-1", "Title", 1, 10.0, 100, "Soft"), std::invalid_argument);
    EXPECT_THROW(PaperBook(1, "", "Title", 1, 10.0, 100, "Soft"), std::invalid_argument);
    EXPECT_THROW(PaperBook(1, "ISBN-1", "", 1, 10.0, 100, "Soft"), std::invalid_argument);
    EXPECT_THROW(PaperBook(1, "ISBN-1", "Title", -1, 10.0, 100, "Soft"), std::invalid_argument);
    EXPECT_THROW(PaperBook(1, "ISBN-1", "Title", 1, -0.01, 100, "Soft"), std::invalid_argument);
    EXPECT_THROW(PaperBook(1, "ISBN-1", "Title", 1, std::numeric_limits<double>::quiet_NaN(), 100, "Soft"),
        std::invalid_argument);
}

TEST(BookTest_Throw, RejectsInvalidPaperAndElectronicFields) {
    EXPECT_THROW(PaperBook(1, "ISBN-1", "Title", 1, 10.0, 0, "Soft"), std::invalid_argument);
    EXPECT_THROW(PaperBook(1, "ISBN-1", "Title", 1, 10.0, 100, ""), std::invalid_argument);
    EXPECT_THROW(ElectronicBook(1, "ISBN-1", "Title", 1, 10.0, "", 5.0), std::invalid_argument);
    EXPECT_THROW(ElectronicBook(1, "ISBN-1", "Title", 1, 10.0, "PDF", 0.0), std::invalid_argument);
}

TEST(BookTest_Throw, RejectsMissingSpecificAttributes) {
    common::Attributes attributes;
    attributes.set("id", 1);
    attributes.set("isbn", std::string("ISBN-1"));
    attributes.set("title", std::string("Title"));
    attributes.set("authorId", 1);
    attributes.set("price", 10.0);

    EXPECT_THROW(PaperBook::fromAttributes(attributes), std::invalid_argument);
    EXPECT_THROW(ElectronicBook::fromAttributes(attributes), std::invalid_argument);
}

}
}
