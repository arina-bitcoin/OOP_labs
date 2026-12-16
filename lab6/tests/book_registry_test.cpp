#include "factories/BookRegistry.hpp"

#include <memory>
#include <stdexcept>
#include <string>

#include <gtest/gtest.h>

#include "models/Book.hpp"
#include "models/ElectronicBook.hpp"
#include "models/PaperBook.hpp"

namespace bookstore::factories {
namespace {

BookData makePaperData(int id, const std::string& title) {
    BookData data{};
    data.id = id;
    data.isbn = "ISBN-" + std::to_string(id);
    data.title = title;
    data.authorId = 1;
    data.price = 100.0;
    data.pageCount = 200;
    data.coverType = "Hardcover";
    return data;
}

BookData makeElectronicData(int id, const std::string& title) {
    BookData data{};
    data.id = id;
    data.isbn = "ISBN-" + std::to_string(id);
    data.title = title;
    data.authorId = 2;
    data.price = 300.0;
    data.fileFormat = "PDF";
    data.fileSizeMb = 8.0;
    return data;
}

TEST(BookRegistryTest, CreatesRegisteredBookTypes) {
    BookRegistry registry;
    registry.registerBookType("paper", [](const BookData& data) {
        return std::make_unique<models::PaperBook>(
            data.id, data.isbn, data.title, data.authorId, data.price, data.pageCount, data.coverType);
    });
    registry.registerBookType("electronic", [](const BookData& data) {
        return std::make_unique<models::ElectronicBook>(
            data.id, data.isbn, data.title, data.authorId, data.price, data.fileFormat, data.fileSizeMb);
    });

    const std::unique_ptr<models::Book> paper = registry.create("paper", makePaperData(1, "Paper Title"));
    const std::unique_ptr<models::Book> electronic = registry.create("electronic", makeElectronicData(2, "E-Book"));

    ASSERT_NE(paper, nullptr);
    EXPECT_EQ(paper->getBookType(), "Paper");
    EXPECT_EQ(paper->getTitle(), "Paper Title");
    ASSERT_NE(electronic, nullptr);
    EXPECT_EQ(electronic->getBookType(), "Electronic");
    EXPECT_EQ(electronic->getTitle(), "E-Book");
}

TEST(BookRegistryTest_Throw, RejectsInvalidRegistration) {
    BookRegistry registry;
    const auto creator = [](const BookData& data) {
        return std::make_unique<models::PaperBook>(
            data.id, data.isbn, data.title, data.authorId, data.price, data.pageCount, data.coverType);
    };
    registry.registerBookType("paper", creator);

    EXPECT_THROW(registry.registerBookType("", creator), std::invalid_argument);
    EXPECT_THROW(registry.registerBookType("empty", nullptr), std::invalid_argument);
    EXPECT_THROW(registry.registerBookType("paper", creator), std::invalid_argument);
}

TEST(BookRegistryTest_Throw, RejectsUnknownTypeAndNullCreatorResult) {
    BookRegistry registry;
    registry.registerBookType("broken", [](const BookData&) { return std::unique_ptr<models::Book>{}; });

    EXPECT_THROW(registry.create("unknown", makePaperData(1, "Title")), std::invalid_argument);
    EXPECT_THROW(registry.create("broken", makePaperData(1, "Title")), std::runtime_error);
}

}
}
