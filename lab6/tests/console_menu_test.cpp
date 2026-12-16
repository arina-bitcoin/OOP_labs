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
#include "criteria/CompositeCriteria.hpp"
#include "criteria/IsbnCriteria.hpp"
#include "criteria/PriceRangeCriteria.hpp"
#include "criteria/TitleCriteria.hpp"
#include "factories/BookRegistry.hpp"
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
#include "ui/ConsoleBookPrinter.hpp"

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
private:
    const int durationMin_;

public:
    static constexpr std::string_view kTypeName = "audio";

    AudioBook(int id, std::string isbn, std::string title, int authorId, double price, int durationMin)
        : Book(id, std::move(isbn), std::move(title), authorId, price), durationMin_(durationMin) {
        if (durationMin_ <= 0) {
            throw std::invalid_argument("Duration must be positive");
        }
    }

    common::Attributes attributes() const override {
        common::Attributes result = Book::attributes();
        result.set("durationMin", durationMin_);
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

    bool updateBook(int id, const std::string&, const common::Attributes&) override {
        updatedId = id;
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

    double calculateTotalPrice() const override {
        return 0.0;
    }

    double calculateAveragePrice() const override {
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

    std::vector<models::Order> getOrdersByBookId(int) const override {
        return {};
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
    ConsoleBookPrinter printer;

    MenuFakes() {
        bookFactory.registerBookType(std::string(AudioBook::kTypeName),
            [](const common::Attributes& attributes) {
                return std::make_unique<AudioBook>(attributes.getInt("id"),
                    attributes.getString("isbn"),
                    attributes.getString("title"),
                    attributes.getInt("authorId"),
                    attributes.getDouble("price"),
                    attributes.getInt("durationMin"));
            },
            {{"durationMin", "Duration (min): ", common::FieldKind::Int}});
        criteriaFactory.registerCriteria("title",
            [](const common::Attributes& params) {
                return std::make_unique<criteria::TitleCriteria>(params.getString("title"));
            },
            {{"title", "Title: ", common::FieldKind::String}});
        criteriaFactory.registerCriteria("priceRange",
            [](const common::Attributes& params) {
                return std::make_unique<criteria::PriceRangeCriteria>(
                    params.getDouble("minPrice"), params.getDouble("maxPrice"));
            },
            {{"minPrice", "Min: ", common::FieldKind::Double}, {"maxPrice", "Max: ", common::FieldKind::Double}});
    }

    std::string run(const std::string& input) {
        ScopedStreamRedirect redirect(input);
        ConsoleMenu menu(bookCommands,
            bookQueries,
            authorCommands,
            authorQueries,
            orderCommands,
            orderQueries,
            bookFactory,
            criteriaFactory,
            printer);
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
    EXPECT_EQ(fakes.bookCommands.lastAddedAttributes.getInt("durationMin"), 600);
    EXPECT_EQ(fakes.bookCommands.lastAddedAttributes.getString("title"), "Dune");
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
        "1\n4\n1\naudio\n1\nISBN-1\nClean Code\n1\n500\naudio\n300\n"
        "7\nand\n2\nsingle\ntitle\nClean\nsingle\npriceRange\n400\n600\n"
        "8\nsingle\ntitle\nClean\n"
        "0\n0\n";

    const std::string output = fakes.run(input);

    EXPECT_EQ(fakes.bookCommands.updatedId, 1);
    EXPECT_EQ(fakes.bookCommands.removedByCriteria, 3U);
    EXPECT_NE(output.find("Matching books: 1\n"), std::string::npos);
    EXPECT_NE(output.find("Removed books: 3\n"), std::string::npos);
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
            {{"pageCount", "Page count: ", FieldKind::Int}, {"coverType", "Cover type: ", FieldKind::String}});
        bookRegistry.registerBookType(std::string(models::ElectronicBook::kTypeName),
            [](const common::Attributes& attributes) {
                return std::make_unique<models::ElectronicBook>(models::ElectronicBook::fromAttributes(attributes));
            },
            {{"fileFormat", "File format: ", FieldKind::String}, {"fileSizeMb", "File size: ", FieldKind::Double}});
        criteriaRegistry.registerCriteria(std::string(criteria::TitleCriteria::kKey),
            [](const common::Attributes& params) {
                return std::make_unique<criteria::TitleCriteria>(params.getString("title"));
            },
            {{"title", "Title substring: ", FieldKind::String}});
        criteriaRegistry.registerCriteria(std::string(criteria::PriceRangeCriteria::kKey),
            [](const common::Attributes& params) {
                return std::make_unique<criteria::PriceRangeCriteria>(
                    params.getDouble("minPrice"), params.getDouble("maxPrice"));
            },
            {{"minPrice", "Min price: ", FieldKind::Double}, {"maxPrice", "Max price: ", FieldKind::Double}});
        bookQueries.registerMetric("price", std::make_unique<services::PriceMetric>());
        bookQueries.registerMetric("pages", std::make_unique<services::PageCountMetric>());
    }

    std::string run(const std::string& input) {
        ScopedStreamRedirect redirect(input);
        ConsoleMenu menu(bookCommands,
            bookQueries,
            authorCommands,
            authorQueries,
            orderCommands,
            orderQueries,
            bookRegistry,
            criteriaRegistry,
            bookPrinter);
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
        "4\n3\npaper\n3\nISBN-3\nOrdered\n1\n450\n250\nSoft\n"
        "0\n"
        "3\n3\n1\n3\n2\n0\n"
        "1\n5\n3\n0\n"
        "3\n5\n1\n3\n2\n3\n1\n0\n"
        "1\n8\nsingle\ntitle\nHobbit\n9\n0\n"
        "2\n5\n1\n0\n"
        "0\n";

    const std::string output = env.run(input);

    EXPECT_NE(output.find("Author added successfully."), std::string::npos);
    EXPECT_NE(output.find("Book updated successfully."), std::string::npos);
    EXPECT_NE(output.find("Order added successfully."), std::string::npos);
    EXPECT_NE(output.find("Error: Cannot remove book with existing orders\n"), std::string::npos);
    EXPECT_NE(output.find("Order removed successfully\n"), std::string::npos);
    EXPECT_NE(output.find("Removed books: 1\n"), std::string::npos);
    EXPECT_NE(output.find("Total books: 1\nTotal price: 450\nAverage price: 450\n"), std::string::npos);
    EXPECT_NE(output.find("Error: Cannot remove author with existing books\n"), std::string::npos);

    EXPECT_EQ(env.bookRepository.findAll().size(), 1U);
    EXPECT_EQ(env.bookRepository.findById(3)->title, "Ordered");
    EXPECT_EQ(env.orderRepository.findAll().size(), 1U);
    EXPECT_EQ(env.authorRepository.findAll().size(), 1U);
}

}
}
