#include "models/Book.hpp"

#include <memory>
#include <string>

#include <gtest/gtest.h>

#include "models/ElectronicBook.hpp"
#include "models/PaperBook.hpp"

namespace bookstore::models {
namespace {

TEST(BookTest, CreatesPaperBookWithValidData) {
    const PaperBook book(1, "978-5-17-000001-1", "The Hobbit", 10, 499.99, 310, "Hardcover");

    EXPECT_EQ(book.getId(), 1);
    EXPECT_EQ(book.getIsbn(), "978-5-17-000001-1");
    EXPECT_EQ(book.getTitle(), "The Hobbit");
    EXPECT_EQ(book.getAuthorId(), 10);
    EXPECT_DOUBLE_EQ(book.getPrice(), 499.99);
    EXPECT_EQ(book.getPageCount(), 310);
    EXPECT_EQ(book.getCoverType(), "Hardcover");
    EXPECT_EQ(book.getBookType(), "Paper");
}

TEST(BookTest, CreatesElectronicBookWithValidData) {
    const ElectronicBook book(2, "978-5-17-000002-2", "Clean Code", 20, 799.5, "EPUB", 4.25);

    EXPECT_EQ(book.getId(), 2);
    EXPECT_EQ(book.getIsbn(), "978-5-17-000002-2");
    EXPECT_EQ(book.getTitle(), "Clean Code");
    EXPECT_EQ(book.getAuthorId(), 20);
    EXPECT_DOUBLE_EQ(book.getPrice(), 799.5);
    EXPECT_EQ(book.getFileFormat(), "EPUB");
    EXPECT_DOUBLE_EQ(book.getFileSizeMb(), 4.25);
    EXPECT_EQ(book.getBookType(), "Electronic");
}

TEST(BookTest, UpdatesTitleAndPriceThroughBaseInterface) {
    std::unique_ptr<Book> book = std::make_unique<PaperBook>(1, "ISBN-1", "Old Title", 5, 100.0, 200, "Soft");

    book->setTitle("New Title");
    book->setPrice(150.75);

    EXPECT_EQ(book->getTitle(), "New Title");
    EXPECT_DOUBLE_EQ(book->getPrice(), 150.75);
}

TEST(BookTest, DisplaysPaperBookInfo) {
    const PaperBook book(1, "ISBN-1", "The Hobbit", 7, 300.0, 250, "Hardcover");

    testing::internal::CaptureStdout();
    book.displayInfo();
    const std::string output = testing::internal::GetCapturedStdout();

    EXPECT_NE(output.find("ID: 1\n"), std::string::npos);
    EXPECT_NE(output.find("ISBN: ISBN-1\n"), std::string::npos);
    EXPECT_NE(output.find("Title: The Hobbit\n"), std::string::npos);
    EXPECT_NE(output.find("Author ID: 7\n"), std::string::npos);
    EXPECT_NE(output.find("Type: Paper\n"), std::string::npos);
    EXPECT_NE(output.find("Page count: 250\n"), std::string::npos);
    EXPECT_NE(output.find("Cover type: Hardcover\n"), std::string::npos);
}

TEST(BookTest, DisplaysElectronicBookInfo) {
    const ElectronicBook book(2, "ISBN-2", "Clean Code", 8, 600.0, "PDF", 12.5);

    testing::internal::CaptureStdout();
    book.displayInfo();
    const std::string output = testing::internal::GetCapturedStdout();

    EXPECT_NE(output.find("Type: Electronic\n"), std::string::npos);
    EXPECT_NE(output.find("File format: PDF\n"), std::string::npos);
    EXPECT_NE(output.find("File size: 12.5 MB\n"), std::string::npos);
}

TEST(BookTest_Throw, RejectsInvalidBookFields) {
    EXPECT_THROW(PaperBook(-1, "ISBN-1", "Title", 1, 10.0, 100, "Soft"), std::invalid_argument);
    EXPECT_THROW(PaperBook(1, "", "Title", 1, 10.0, 100, "Soft"), std::invalid_argument);
    EXPECT_THROW(PaperBook(1, "ISBN-1", "", 1, 10.0, 100, "Soft"), std::invalid_argument);
    EXPECT_THROW(PaperBook(1, "ISBN-1", "Title", -1, 10.0, 100, "Soft"), std::invalid_argument);
    EXPECT_THROW(PaperBook(1, "ISBN-1", "Title", 1, -0.01, 100, "Soft"), std::invalid_argument);
}

TEST(BookTest_Throw, RejectsInvalidPaperBookFields) {
    EXPECT_THROW(PaperBook(1, "ISBN-1", "Title", 1, 10.0, 0, "Soft"), std::invalid_argument);
    EXPECT_THROW(PaperBook(1, "ISBN-1", "Title", 1, 10.0, -5, "Soft"), std::invalid_argument);
    EXPECT_THROW(PaperBook(1, "ISBN-1", "Title", 1, 10.0, 100, ""), std::invalid_argument);
}

TEST(BookTest_Throw, RejectsInvalidElectronicBookFields) {
    EXPECT_THROW(ElectronicBook(1, "ISBN-1", "Title", 1, 10.0, "", 5.0), std::invalid_argument);
    EXPECT_THROW(ElectronicBook(1, "ISBN-1", "Title", 1, 10.0, "PDF", 0.0), std::invalid_argument);
    EXPECT_THROW(ElectronicBook(1, "ISBN-1", "Title", 1, 10.0, "PDF", -1.5), std::invalid_argument);
}

TEST(BookTest_Throw, RejectsInvalidUpdatesAndKeepsState) {
    PaperBook book(1, "ISBN-1", "Title", 1, 100.0, 100, "Soft");

    EXPECT_THROW(book.setTitle(""), std::invalid_argument);
    EXPECT_THROW(book.setPrice(-1.0), std::invalid_argument);
    EXPECT_EQ(book.getTitle(), "Title");
    EXPECT_DOUBLE_EQ(book.getPrice(), 100.0);
}

}
}
