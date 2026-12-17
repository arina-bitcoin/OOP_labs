#include "services/BookQueryService.hpp"

#include <memory>
#include <string>
#include <vector>

#include <gtest/gtest.h>

#include "common/Attributes.hpp"
#include "criteria/CompositeCriteria.hpp"
#include "criteria/PriceRangeCriteria.hpp"
#include "criteria/TitleCriteria.hpp"
#include "models/Author.hpp"
#include "models/BookInfo.hpp"
#include "models/ElectronicBook.hpp"
#include "models/PaperBook.hpp"
#include "repositories/AuthorRepository.hpp"
#include "repositories/BookRepository.hpp"
#include "services/BookMetrics.hpp"

namespace bookstore::services {
namespace {

struct BookQueryServiceEnv {
    BookQueryServiceEnv() {
        authors.add(models::Author(1, "J.R.R.", "Tolkien", "UK"));
        authors.add(models::Author(2, "Robert", "Martin", "USA"));
        service.registerMetric("price", std::make_unique<PriceMetric>());
        service.registerMetric("pages", std::make_unique<PageCountMetric>());
        service.registerMetric("fileSize", std::make_unique<FileSizeMetric>());
    }

    void addPaper(int id, int authorId, const std::string& title, double price, int pages) {
        bookRepository.add(std::make_unique<models::PaperBook>(
            id, "ISBN-" + std::to_string(id), title, authorId, price, pages, "Soft"));
    }

    void addElectronic(int id, int authorId, const std::string& title, double price, double sizeMb) {
        bookRepository.add(std::make_unique<models::ElectronicBook>(
            id, "ISBN-" + std::to_string(id), title, authorId, price, "PDF", sizeMb));
    }

    repositories::BookRepository bookRepository;
    repositories::AuthorRepository authors;
    BookQueryService service{bookRepository, authors};
};

TEST(BookQueryServiceTest, EnrichesBooksWithAuthorNameAndFindsByCompositeCriteria) {
    BookQueryServiceEnv env;
    env.addPaper(1, 1, "Clean Code", 500.0, 400);
    env.addPaper(2, 2, "Clean Architecture", 700.0, 300);
    env.addElectronic(3, 1, "The Hobbit", 400.0, 5.0);

    std::vector<std::unique_ptr<criteria::IBookCriteria>> children;
    children.push_back(std::make_unique<criteria::TitleCriteria>("Clean"));
    children.push_back(std::make_unique<criteria::PriceRangeCriteria>(400.0, 600.0));
    const criteria::AndCriteria criterion(std::move(children));

    const std::vector<models::BookInfo> found = env.service.findBooks(criterion);
    const auto single = env.service.getBookById(3);

    ASSERT_EQ(found.size(), 1U);
    EXPECT_EQ(found[0].id, 1);
    EXPECT_EQ(found[0].authorName, "J.R.R. Tolkien");
    EXPECT_EQ(env.service.countBooks(criterion), 1U);
    ASSERT_TRUE(single.has_value());
    EXPECT_EQ(single->authorName, "J.R.R. Tolkien");
}

TEST(BookQueryServiceTest, CountsWithTheSameEnrichedViewAsSearch) {
    BookQueryServiceEnv env;
    env.addPaper(1, 1, "Clean Code", 500.0, 400);
    env.addPaper(2, 2, "Clean Architecture", 700.0, 300);

    class AuthorNameCriteria : public criteria::IBookCriteria {
    public:
        bool matches(const models::BookInfo& book) const override {
            return book.authorName.find("Tolkien") != std::string::npos;
        }
    };

    const AuthorNameCriteria criterion;
    EXPECT_EQ(env.service.countBooks(criterion), env.service.findBooks(criterion).size());
    EXPECT_EQ(env.service.countBooks(criterion), 1U);
}

TEST(BookQueryServiceTest, CalculatesTotalAndAveragePerMetric) {
    BookQueryServiceEnv env;
    env.addPaper(1, 1, "First", 100.0, 100);
    env.addPaper(2, 2, "Second", 200.0, 300);
    env.addElectronic(3, 1, "Third", 450.0, 10.0);

    EXPECT_DOUBLE_EQ(env.service.calculateTotal("price"), 750.0);
    EXPECT_DOUBLE_EQ(env.service.calculateAverage("price"), 250.0);
    EXPECT_DOUBLE_EQ(env.service.calculateTotal("pages"), 400.0);
    EXPECT_DOUBLE_EQ(env.service.calculateAverage("pages"), 200.0);
    EXPECT_DOUBLE_EQ(env.service.calculateTotal("fileSize"), 10.0);
    EXPECT_DOUBLE_EQ(env.service.calculateAverage("fileSize"), 10.0);
}

TEST(BookQueryServiceTest, SupportsDifferentTopNMetrics) {
    BookQueryServiceEnv env;
    env.addPaper(1, 1, "Short", 100.0, 150);
    env.addPaper(2, 1, "Long", 200.0, 900);
    env.addPaper(3, 1, "Medium", 800.0, 400);
    env.addElectronic(4, 2, "E-Book", 300.0, 25.0);

    const std::vector<models::BookInfo> byPrice = env.service.getTopN("price", 2);
    const std::vector<models::BookInfo> byPages = env.service.getTopN("pages", 5);
    const std::vector<models::BookInfo> bySize = env.service.getTopN("fileSize", 5);

    ASSERT_EQ(byPrice.size(), 2U);
    EXPECT_EQ(byPrice[0].id, 3);
    EXPECT_EQ(byPrice[1].id, 4);

    ASSERT_EQ(byPages.size(), 3U);
    EXPECT_EQ(byPages[0].id, 2);
    EXPECT_EQ(byPages[1].id, 3);
    EXPECT_EQ(byPages[2].id, 1);

    ASSERT_EQ(bySize.size(), 1U);
    EXPECT_EQ(bySize[0].id, 4);
    EXPECT_EQ(env.service.metricKeys(), std::vector<std::string>({"fileSize", "pages", "price"}));
}

TEST(BookQueryServiceTest, MetricsDependOnAttributesRatherThanConcreteBookType) {
    models::BookInfo comic;
    comic.bookType = "comic";
    comic.attributes.set(models::PaperBook::kPageCountKey, 750);

    models::BookInfo audioWithSize;
    audioWithSize.bookType = "audio";
    audioWithSize.attributes.set(models::ElectronicBook::kFileSizeMbKey, 42.5);

    const PageCountMetric pageMetric;
    const FileSizeMetric sizeMetric;

    ASSERT_TRUE(pageMetric.valueOf(comic).has_value());
    EXPECT_DOUBLE_EQ(*pageMetric.valueOf(comic), 750.0);
    ASSERT_TRUE(sizeMetric.valueOf(audioWithSize).has_value());
    EXPECT_DOUBLE_EQ(*sizeMetric.valueOf(audioWithSize), 42.5);
}

TEST(BookQueryServiceTest_Fail, ReturnsEmptyResultsAndZeroStatsWhenRepositoryIsEmpty) {
    const BookQueryServiceEnv env;

    EXPECT_TRUE(env.service.findBooks(criteria::TitleCriteria("Anything")).empty());
    EXPECT_EQ(env.service.countBooks(criteria::TitleCriteria("Anything")), 0U);
    EXPECT_TRUE(env.service.getAllBooks().empty());
    EXPECT_FALSE(env.service.getBookById(1).has_value());
    EXPECT_DOUBLE_EQ(env.service.calculateTotal("price"), 0.0);
    EXPECT_DOUBLE_EQ(env.service.calculateAverage("price"), 0.0);
    EXPECT_TRUE(env.service.getTopN("price", 5).empty());
}

TEST(BookQueryServiceTest_Throw, RejectsUnknownOrDuplicateMetric) {
    BookQueryServiceEnv env;

    EXPECT_THROW(env.service.calculateTotal("unknown"), std::invalid_argument);
    EXPECT_THROW(env.service.calculateAverage("unknown"), std::invalid_argument);
    EXPECT_THROW(env.service.getTopN("unknown", 3), std::invalid_argument);
    EXPECT_THROW(env.service.registerMetric("price", std::make_unique<PriceMetric>()), std::invalid_argument);
}

}
}
