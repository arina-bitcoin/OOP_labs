#include "ui/ConsoleMenu.hpp"

#include <iostream>
#include <memory>
#include <sstream>
#include <streambuf>
#include <string>

#include <gtest/gtest.h>

#include "criteria/IsbnCriteria.hpp"
#include "criteria/TitleCriteria.hpp"
#include "factories/BookRegistry.hpp"
#include "factories/CriteriaRegistry.hpp"
#include "models/ElectronicBook.hpp"
#include "models/PaperBook.hpp"
#include "repositories/BookRepository.hpp"
#include "services/BookCommandService.hpp"
#include "services/BookQueryService.hpp"

namespace bookstore::ui {
namespace {

class ScopedStreamRedirect {
public:
    explicit ScopedStreamRedirect(const std::string& input)
        : input_(input), oldCin_(std::cin.rdbuf(input_.rdbuf())), oldCout_(std::cout.rdbuf(output_.rdbuf())) {}

    ~ScopedStreamRedirect() {
        std::cin.rdbuf(oldCin_);
        std::cout.rdbuf(oldCout_);
    }

    std::string output() const {
        return output_.str();
    }

private:
    std::istringstream input_;
    std::ostringstream output_;
    std::streambuf* oldCin_;
    std::streambuf* oldCout_;
};

struct ConsoleMenuEnv {
    ConsoleMenuEnv() {
        bookRegistry.registerBookType("paper", [](const factories::BookData& data) {
            return std::make_unique<models::PaperBook>(
                data.id, data.isbn, data.title, data.authorId, data.price, data.pageCount, data.coverType);
        });
        bookRegistry.registerBookType("electronic", [](const factories::BookData& data) {
            return std::make_unique<models::ElectronicBook>(
                data.id, data.isbn, data.title, data.authorId, data.price, data.fileFormat, data.fileSizeMb);
        });
        criteriaRegistry.registerCriteria(
            "isbn", [](const std::string& value) { return std::make_unique<criteria::IsbnCriteria>(value); });
        criteriaRegistry.registerCriteria(
            "title", [](const std::string& value) { return std::make_unique<criteria::TitleCriteria>(value); });
    }

    std::string runWithInput(const std::string& input) {
        ScopedStreamRedirect redirect(input);
        ConsoleMenu menu(commandService, queryService);
        menu.run();
        return redirect.output();
    }

    repositories::BookRepository bookRepository;
    factories::BookRegistry bookRegistry;
    factories::CriteriaRegistry criteriaRegistry;
    services::BookCommandService commandService{bookRepository, bookRegistry, criteriaRegistry};
    services::BookQueryService queryService{bookRepository, criteriaRegistry};
};

TEST(ConsoleMenuTest, ExitsImmediatelyOnZeroChoice) {
    ConsoleMenuEnv env;

    const std::string output = env.runWithInput("0\n");

    EXPECT_NE(output.find("BOOK STORE"), std::string::npos);
    EXPECT_NE(output.find("Goodbye!"), std::string::npos);
}

TEST(ConsoleMenuTest, AddsSearchesShowsStatsAndRemovesBook) {
    ConsoleMenuEnv env;
    const std::string input =
        "2\n1\nISBN-1\nThe Hobbit\n1\n500.5\npaper\n300\nHardcover\n"
        "4\ntitle\nHobbit\n"
        "5\n"
        "3\n1\n"
        "1\n"
        "0\n";

    const std::string output = env.runWithInput(input);

    EXPECT_NE(output.find("Book added successfully."), std::string::npos);
    EXPECT_NE(output.find("Title: The Hobbit\n"), std::string::npos);
    EXPECT_NE(output.find("Page count: 300\n"), std::string::npos);
    EXPECT_NE(output.find("Total books: 1\nTotal price: 500.5\nAverage price: 500.5\n"), std::string::npos);
    EXPECT_NE(output.find("Book removed successfully\n"), std::string::npos);
    EXPECT_NE(output.find("No books found.\n"), std::string::npos);
    EXPECT_TRUE(env.bookRepository.findAll().empty());
}

TEST(ConsoleMenuTest, ReportsErrorsForInvalidChoiceDuplicateAndMissingBook) {
    ConsoleMenuEnv env;
    const std::string input =
        "9\n"
        "2\n1\nISBN-1\nFirst\n1\n100\npaper\n50\nSoft\n"
        "2\n1\nISBN-1\nDuplicate\n1\n100\npaper\n50\nSoft\n"
        "3\n99\n"
        "0\n";

    const std::string output = env.runWithInput(input);

    EXPECT_NE(output.find("Unknown menu option\n"), std::string::npos);
    EXPECT_NE(output.find("Error: Book already exists\n"), std::string::npos);
    EXPECT_NE(output.find("Book not found\n"), std::string::npos);
}

TEST(ConsoleMenuTest, RetriesAfterInvalidNumberInput) {
    ConsoleMenuEnv env;
    const std::string output = env.runWithInput("abc\n-1\n0\n");

    EXPECT_NE(output.find("Invalid input. Try again.\n"), std::string::npos);
    EXPECT_NE(output.find("Goodbye!"), std::string::npos);
}

TEST(ConsoleMenuTest, StopsCleanlyOnEndOfInput) {
    ConsoleMenuEnv env;

    const std::string output = env.runWithInput("");

    EXPECT_NE(output.find("Error: Unexpected end of input\n"), std::string::npos);
}

}
}
