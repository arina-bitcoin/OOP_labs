#include "ui/ConsoleMenu.hpp"

#include <iostream>
#include <memory>
#include <sstream>
#include <streambuf>
#include <string>
#include <utility>
#include <vector>

#include <gtest/gtest.h>

#include "common/Attributes.hpp"
#include "common/FieldDescriptor.hpp"
#include "criteria/IsbnCriteria.hpp"
#include "criteria/PriceRangeCriteria.hpp"
#include "criteria/TitleCriteria.hpp"
#include "factories/BookRegistry.hpp"
#include "factories/CriteriaComposerRegistry.hpp"
#include "factories/CriteriaComposers.hpp"
#include "factories/CriteriaRegistry.hpp"
#include "models/Author.hpp"
#include "models/Book.hpp"
#include "models/BookInfo.hpp"
#include "models/ElectronicBook.hpp"
#include "models/Order.hpp"
#include "models/PaperBook.hpp"
#include "repositories/AuthorRepository.hpp"
#include "repositories/BookRepository.hpp"
#include "repositories/OrderRepository.hpp"
#include "services/AuthorCommandService.hpp"
#include "services/AuthorQueryService.hpp"
#include "services/BookCommandService.hpp"
#include "services/BookMetrics.hpp"
#include "services/BookQueryService.hpp"
#include "services/OrderCommandService.hpp"
#include "services/OrderQueryService.hpp"
#include "ui/AuthorsMenu.hpp"
#include "ui/BooksMenu.hpp"
#include "ui/ConsoleBookPrinter.hpp"
#include "ui/CriteriaPrompter.hpp"
#include "ui/OrdersMenu.hpp"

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

class AudioBook : public models::Book {
public:
    static constexpr std::string_view kTypeName = "audio";
    inline static const std::string kDurationMinKey = "durationMin";

private:
    const int durationMin_;

public:
    AudioBook(int id, std::string isbn, std::string title, int authorId, double price, int durationMin)
        : Book(id, std::move(isbn), std::move(title), authorId, price), durationMin_(durationMin) {
        if (durationMin_ <= 0) {
            throw std::invalid_argument("Duration must be positive");
        }
    }

    common::Attributes attributes() const override {
        common::Attributes result = Book::attributes();
        result.set(kDurationMinKey, durationMin_);
        return result;
    }

    std::string getBookType() const override {
        return std::string(kTypeName);
    }
};

class FakeBookCommandService : public services::IBookCommandService {
public:
    std::string lastAddedType;
    common::Attributes lastAddedAttributes;
    int updatedId{0};
    int removedId{0};
    std::size_t removedByCriteria{0};

    void addBook(const std::string& type, const common::Attributes& attributes) override {
        lastAddedType = type;
        lastAddedAttributes = attributes;
    }

    bool updateBook(const std::string&, const common::Attributes& attributes) override {
        updatedId = attributes.getInt(models::Book::kIdKey);
        return true;
    }

    bool removeBook(int id) override {
        removedId = id;
        return true;
    }

    std::size_t removeBooksByCriteria(const criteria::IBookCriteria&) override {
        return removedByCriteria;
    }
};

class FakeBookQueryService : public services::IBookQueryService {
public:
    std::vector<models::BookInfo> books;

    std::optional<models::BookInfo> getBookById(int id) const override {
        for (const auto& book : books) {
            if (book.id == id) {
                return book;
            }
        }
        return std::nullopt;
    }

    std::vector<models::BookInfo> getAllBooks() const override {
        return books;
    }

    std::vector<models::BookInfo> findBooks(const criteria::IBookCriteria& criterion) const override {
        std::vector<models::BookInfo> result;
        for (const auto& book : books) {
            if (criterion.matches(book)) {
                result.push_back(book);
            }
        }
        return result;
    }

    std::size_t countBooks(const criteria::IBookCriteria& criterion) const override {
        return findBooks(criterion).size();
    }

    double calculateTotal(const std::string&) const override {
        return 0.0;
    }

    double calculateAverage(const std::string&) const override {
        return 0.0;
    }

    std::vector<std::string> metricKeys() const override {
        return {"price"};
    }

    std::vector<models::BookInfo> getTopN(const std::string&, std::size_t count) const override {
        return std::vector<models::BookInfo>(books.begin(), books.begin() + static_cast<std::ptrdiff_t>(count));
    }
};

class FakeAuthorCommandService : public services::IAuthorCommandService {
public:
    int addedId{0};
    int removedId{0};

    void addAuthor(const models::Author& author) override {
        addedId = author.getId();
    }

    bool updateAuthor(const models::Author&) override {
        return true;
    }

    bool removeAuthor(int id) override {
        removedId = id;
        return true;
    }
};

class FakeAuthorQueryService : public services::IAuthorQueryService {
public:
    std::vector<models::Author> authors;

    std::optional<models::Author> getAuthorById(int id) const override {
        for (const auto& author : authors) {
            if (author.getId() == id) {
                return author;
            }
        }
        return std::nullopt;
    }

    std::vector<models::Author> getAllAuthors() const override {
        return authors;
    }
};

class FakeOrderCommandService : public services::IOrderCommandService {
public:
    int addedBookId{0};
    int addedQuantity{0};

    void addOrder(int, int bookId, int quantity) override {
        addedBookId = bookId;
        addedQuantity = quantity;
    }

    bool updateOrderQuantity(int, int) override {
        return true;
    }

    bool removeOrder(int) override {
        return true;
    }
};

class FakeOrderQueryService : public services::IOrderQueryService {
public:
    std::vector<models::Order> orders;

    std::optional<models::Order> getOrderById(int id) const override {
        for (const auto& order : orders) {
            if (order.getId() == id) {
                return order;
            }
        }
        return std::nullopt;
    }

    std::vector<models::Order> getAllOrders() const override {
        return orders;
    }
};

struct MenuFakes {
    FakeBookCommandService bookCommands;
    FakeBookQueryService bookQueries;
    FakeAuthorCommandService authorCommands;
    FakeAuthorQueryService authorQueries;
    FakeOrderCommandService orderCommands;
    FakeOrderQueryService orderQueries;
    factories::BookRegistry bookFactory;
    factories::CriteriaRegistry criteriaFactory;
    factories::CriteriaComposerRegistry composers;
    ConsoleBookPrinter printer;

    MenuFakes() {
        bookFactory.registerBookType(std::string(AudioBook::kTypeName),
            [](const common::Attributes& attributes) {
                return std::make_unique<AudioBook>(attributes.getInt(models::Book::kIdKey),
                    attributes.getString(models::Book::kIsbnKey),
                    attributes.getString(models::Book::kTitleKey),
                    attributes.getInt(models::Book::kAuthorIdKey),
                    attributes.getDouble(models::Book::kPriceKey),
                    attributes.getInt(AudioBook::kDurationMinKey));
            },
            {{AudioBook::kDurationMinKey, "Duration (min): ", common::FieldKind::Int}});
        criteriaFactory.registerCriteria(std::string(criteria::TitleCriteria::kKey),
            [](const common::Attributes& params) {
                return std::make_unique<criteria::TitleCriteria>(
                    params.getString(criteria::TitleCriteria::kTitleParamKey));
            },
            {{criteria::TitleCriteria::kTitleParamKey, "Title: ", common::FieldKind::String}});
        criteriaFactory.registerCriteria(std::string(criteria::PriceRangeCriteria::kKey),
            [](const common::Attributes& params) {
                return std::make_unique<criteria::PriceRangeCriteria>(
                    params.getDouble(criteria::PriceRangeCriteria::kMinPriceParamKey),
                    params.getDouble(criteria::PriceRangeCriteria::kMaxPriceParamKey));
            },
            {{criteria::PriceRangeCriteria::kMinPriceParamKey, "Min: ", common::FieldKind::Double},
                {criteria::PriceRangeCriteria::kMaxPriceParamKey, "Max: ", common::FieldKind::Double}});
        composers.registerComposer("and", std::make_unique<factories::AndCriteriaComposer>());
        composers.registerComposer("not", std::make_unique<factories::NotCriteriaComposer>());
        composers.registerComposer("oneOf", std::make_unique<factories::OneOfCriteriaComposer>());
    }

    std::string run(const std::string& input) {
        CriteriaPrompter prompter(criteriaFactory, composers);
        BooksMenu booksMenu(bookCommands, bookQueries, bookFactory, printer, prompter);
        AuthorsMenu authorsMenu(authorCommands, authorQueries);
        OrdersMenu ordersMenu(orderCommands, orderQueries);
        ConsoleMenu menu(booksMenu, authorsMenu, ordersMenu);

        ScopedStreamRedirect redirect(input);
        menu.run();
        return redirect.output();
    }
};

TEST(ConsoleMenuUnitTest, AddsNewBookTypeDrivenOnlyByFactoryDescriptors) {
    MenuFakes fakes;

    const std::string output = fakes.run("1\n3\naudio\n5\nISBN-5\nDune\n1\n450\naudio\n600\n0\n0\n");

    EXPECT_NE(output.find("Available book types: audio"), std::string::npos);
    EXPECT_NE(output.find("Duration (min): "), std::string::npos);
    EXPECT_EQ(fakes.bookCommands.lastAddedType, "audio");
    EXPECT_EQ(fakes.bookCommands.lastAddedAttributes.getInt(AudioBook::kDurationMinKey), 600);
    EXPECT_EQ(fakes.bookCommands.lastAddedAttributes.getString(models::Book::kTitleKey), "Dune");
}

TEST(ConsoleMenuUnitTest, DelegatesUpdateCountRemoveAndCompositeSearchToServiceInterfaces) {
    MenuFakes fakes;
    models::BookInfo book;
    book.id = 1;
    book.title = "Clean Code";
    book.price = 500.0;
    fakes.bookQueries.books.push_back(book);
    fakes.bookCommands.removedByCriteria = 3;

    const std::string input =
        "1\n4\naudio\n1\nISBN-1\nClean Code\n1\n500\n300\n"
        "7\nand\n2\ntitle\nClean\npriceRange\n400\n600\n"
        "8\ntitle\nClean\n"
        "0\n0\n";

    const std::string output = fakes.run(input);

    EXPECT_EQ(fakes.bookCommands.updatedId, 1);
    EXPECT_EQ(fakes.bookCommands.removedByCriteria, 3U);
    EXPECT_NE(output.find("Matching books: 1\n"), std::string::npos);
    EXPECT_NE(output.find("Removed books: 3\n"), std::string::npos);
}

TEST(ConsoleMenuUnitTest, SupportsOneOfModeFromComposerRegistryWithoutMenuChanges) {
    MenuFakes fakes;
    models::BookInfo book;
    book.id = 1;
    book.title = "Clean Code";
    book.price = 500.0;
    fakes.bookQueries.books.push_back(book);

    const std::string input =
        "1\n7\noneOf\n2\ntitle\nClean\npriceRange\n100\n200\n"
        "7\noneOf\n2\ntitle\nClean\npriceRange\n400\n600\n"
        "0\n0\n";

    const std::string output = fakes.run(input);

    EXPECT_NE(output.find("modes: and not oneOf"), std::string::npos);
    EXPECT_NE(output.find("Matching books: 1\n"), std::string::npos);
    EXPECT_NE(output.find("Matching books: 0\n"), std::string::npos);
}

TEST(ConsoleMenuUnitTest, RejectsHugeCriteriaCountWithoutAllocating) {
    MenuFakes fakes;

    const std::string output = fakes.run("1\n7\nand\n2000000000\n0\n0\n");

    EXPECT_NE(output.find("Error: Mode 'and' accepts from 1 to 64 criteria\n"), std::string::npos);
}

TEST(ConsoleMenuUnitTest, DelegatesAuthorAndOrderOperationsToInterfaces) {
    MenuFakes fakes;

    const std::string input =
        "2\n3\n7\nRobert\nMartin\nUSA\n5\n7\n0\n"
        "3\n3\n9\n5\n2\n0\n"
        "0\n";

    const std::string output = fakes.run(input);

    EXPECT_EQ(fakes.authorCommands.addedId, 7);
    EXPECT_EQ(fakes.authorCommands.removedId, 7);
    EXPECT_EQ(fakes.orderCommands.addedBookId, 5);
    EXPECT_EQ(fakes.orderCommands.addedQuantity, 2);
    EXPECT_NE(output.find("Author added successfully."), std::string::npos);
    EXPECT_NE(output.find("Order added successfully."), std::string::npos);
}

TEST(ConsoleMenuUnitTest, ExitsImmediatelyOrStopsOnEndOfInput) {
    MenuFakes fakes;

    EXPECT_NE(fakes.run("0\n").find("Goodbye!"), std::string::npos);
    EXPECT_NE(fakes.run("").find("Error: Unexpected end of input\n"), std::string::npos);
}

struct IntegratedMenuEnv {
    repositories::BookRepository bookRepository;
    repositories::AuthorRepository authorRepository;
    repositories::OrderRepository orderRepository;
    factories::BookRegistry bookRegistry;
    factories::CriteriaRegistry criteriaRegistry;
    factories::CriteriaComposerRegistry composers;
    services::BookCommandService bookCommands{bookRepository, bookRegistry, authorRepository, orderRepository};
    services::BookQueryService bookQueries{bookRepository, authorRepository};
    services::AuthorCommandService authorCommands{authorRepository, bookRepository};
    services::AuthorQueryService authorQueries{authorRepository};
    services::OrderCommandService orderCommands{orderRepository, bookRepository};
    services::OrderQueryService orderQueries{orderRepository};
    ConsoleBookPrinter bookPrinter;

    IntegratedMenuEnv() {
        using common::FieldKind;
        bookRegistry.registerBookType(std::string(models::PaperBook::kTypeName),
            [](const common::Attributes& attributes) {
                return std::make_unique<models::PaperBook>(models::PaperBook::fromAttributes(attributes));
            },
            {{models::PaperBook::kPageCountKey, "Page count: ", FieldKind::Int},
                {models::PaperBook::kCoverTypeKey, "Cover type: ", FieldKind::String}});
        bookRegistry.registerBookType(std::string(models::ElectronicBook::kTypeName),
            [](const common::Attributes& attributes) {
                return std::make_unique<models::ElectronicBook>(models::ElectronicBook::fromAttributes(attributes));
            },
            {{models::ElectronicBook::kFileFormatKey, "File format: ", FieldKind::String},
                {models::ElectronicBook::kFileSizeMbKey, "File size: ", FieldKind::Double}});
        criteriaRegistry.registerCriteria(std::string(criteria::TitleCriteria::kKey),
            [](const common::Attributes& params) {
                return std::make_unique<criteria::TitleCriteria>(
                    params.getString(criteria::TitleCriteria::kTitleParamKey));
            },
            {{criteria::TitleCriteria::kTitleParamKey, "Title substring: ", FieldKind::String}});
        criteriaRegistry.registerCriteria(std::string(criteria::PriceRangeCriteria::kKey),
            [](const common::Attributes& params) {
                return std::make_unique<criteria::PriceRangeCriteria>(
                    params.getDouble(criteria::PriceRangeCriteria::kMinPriceParamKey),
                    params.getDouble(criteria::PriceRangeCriteria::kMaxPriceParamKey));
            },
            {{criteria::PriceRangeCriteria::kMinPriceParamKey, "Min price: ", FieldKind::Double},
                {criteria::PriceRangeCriteria::kMaxPriceParamKey, "Max price: ", FieldKind::Double}});
        composers.registerComposer("and", std::make_unique<factories::AndCriteriaComposer>());
        composers.registerComposer("or", std::make_unique<factories::OrCriteriaComposer>());
        composers.registerComposer("not", std::make_unique<factories::NotCriteriaComposer>());
        composers.registerComposer("oneOf", std::make_unique<factories::OneOfCriteriaComposer>());
        bookQueries.registerMetric("price", std::make_unique<services::PriceMetric>());
        bookQueries.registerMetric("pages", std::make_unique<services::PageCountMetric>());
    }

    std::string run(const std::string& input) {
        CriteriaPrompter prompter(criteriaRegistry, composers);
        BooksMenu booksMenu(bookCommands, bookQueries, bookRegistry, bookPrinter, prompter);
        AuthorsMenu authorsMenu(authorCommands, authorQueries);
        OrdersMenu ordersMenu(orderCommands, orderQueries);
        ConsoleMenu menu(booksMenu, authorsMenu, ordersMenu);

        ScopedStreamRedirect redirect(input);
        menu.run();
        return redirect.output();
    }
};

TEST(ConsoleMenuIntegrationTest, CoversFullLifecycleAcrossAllThreeTables) {
    IntegratedMenuEnv env;
    const std::string input =
        "2\n3\n1\nJ.R.R.\nTolkien\nUK\n1\n0\n"
        "1\n3\npaper\n1\nISBN-1\nThe Hobbit\n1\n500\n300\nHardcover\n"
        "3\npaper\n3\nISBN-3\nOrdered\n1\n400\n200\nSoft\n"
        "4\npaper\n3\nISBN-3\nOrdered\n1\n450\n250\nSoft\n"
        "0\n"
        "3\n3\n1\n3\n2\n0\n"
        "1\n5\n3\n0\n"
        "3\n5\n1\n3\n2\n3\n1\n0\n"
        "1\n8\ntitle\nHobbit\n9\nprice\n0\n"
        "2\n5\n1\n0\n"
        "0\n";

    const std::string output = env.run(input);

    EXPECT_NE(output.find("Author added successfully."), std::string::npos);
    EXPECT_NE(output.find("Book updated successfully."), std::string::npos);
    EXPECT_NE(output.find("Order added successfully."), std::string::npos);
    EXPECT_NE(output.find("Error: Cannot remove book with existing orders\n"), std::string::npos);
    EXPECT_NE(output.find("Order removed successfully\n"), std::string::npos);
    EXPECT_NE(output.find("Removed books: 1\n"), std::string::npos);
    EXPECT_NE(output.find("Total books: 1\n"), std::string::npos);
    EXPECT_NE(output.find("Total price: 450\nAverage price: 450\n"), std::string::npos);
    EXPECT_NE(output.find("Error: Cannot remove author with existing books\n"), std::string::npos);

    EXPECT_EQ(env.bookRepository.findAll().size(), 1U);
    EXPECT_EQ(env.bookRepository.findById(3)->title, "Ordered");
    EXPECT_EQ(env.orderRepository.findAll().size(), 1U);
    EXPECT_EQ(env.authorRepository.findAll().size(), 1U);
}

}
}
