#include "criteria/IsbnCriteria.hpp"

#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

#include <gtest/gtest.h>

#include "criteria/AuthorCountryCriteria.hpp"
#include "criteria/CompositeCriteria.hpp"
#include "criteria/PriceRangeCriteria.hpp"
#include "criteria/TitleCriteria.hpp"
#include "models/Author.hpp"
#include "models/BookInfo.hpp"
#include "repositories/AuthorRepository.hpp"

namespace bookstore::criteria {
namespace {

models::BookInfo makeBookInfo(int id, const std::string& isbn, const std::string& title, int authorId, double price) {
    models::BookInfo info;
    info.id = id;
    info.isbn = isbn;
    info.title = title;
    info.authorId = authorId;
    info.price = price;
    return info;
}

TEST(CriteriaTest, MatchesByIsbnTitleAndPriceRange) {
    const models::BookInfo book = makeBookInfo(1, "ISBN-1", "The Lord of the Rings", 1, 600.0);

    EXPECT_TRUE(IsbnCriteria("ISBN-1").matches(book));
    EXPECT_TRUE(TitleCriteria("Lord of").matches(book));
    EXPECT_TRUE(PriceRangeCriteria(500.0, 700.0).matches(book));
    EXPECT_TRUE(PriceRangeCriteria(600.0, 600.0).matches(book));
}

TEST(CriteriaTest, MatchesAuthorCountryThroughRepositorySnapshot) {
    repositories::AuthorRepository authors;
    authors.add(models::Author(1, "J.R.R.", "Tolkien", "UK"));
    authors.add(models::Author(2, "Robert", "Martin", "USA"));

    const AuthorCountryCriteria ukAuthors("UK", authors);

    EXPECT_TRUE(ukAuthors.matches(makeBookInfo(1, "ISBN-1", "The Hobbit", 1, 500.0)));
    EXPECT_FALSE(ukAuthors.matches(makeBookInfo(2, "ISBN-2", "Clean Code", 2, 500.0)));
}

TEST(CriteriaTest, ComposesCriteriaWithAndOrOneOfNot) {
    const models::BookInfo book = makeBookInfo(1, "ISBN-1", "Clean Code", 1, 500.0);

    std::vector<std::unique_ptr<IBookCriteria>> andChildren;
    andChildren.push_back(std::make_unique<TitleCriteria>("Clean"));
    andChildren.push_back(std::make_unique<PriceRangeCriteria>(400.0, 600.0));
    const AndCriteria andCriterion(std::move(andChildren));

    std::vector<std::unique_ptr<IBookCriteria>> orChildren;
    orChildren.push_back(std::make_unique<TitleCriteria>("Hobbit"));
    orChildren.push_back(std::make_unique<IsbnCriteria>("ISBN-1"));
    const OrCriteria orCriterion(std::move(orChildren));

    std::vector<std::unique_ptr<IBookCriteria>> oneOfChildren;
    oneOfChildren.push_back(std::make_unique<TitleCriteria>("Clean"));
    oneOfChildren.push_back(std::make_unique<TitleCriteria>("Hobbit"));
    const OneOfCriteria oneOfCriterion(std::move(oneOfChildren));

    const NotCriteria notCriterion(std::make_unique<TitleCriteria>("Hobbit"));

    EXPECT_TRUE(andCriterion.matches(book));
    EXPECT_TRUE(orCriterion.matches(book));
    EXPECT_TRUE(oneOfCriterion.matches(book));
    EXPECT_TRUE(notCriterion.matches(book));
}

TEST(CriteriaTest_Fail, RejectsNonMatchingValues) {
    const models::BookInfo book = makeBookInfo(1, "ISBN-1", "Clean Code", 1, 500.0);

    EXPECT_FALSE(IsbnCriteria("ISBN-2").matches(book));
    EXPECT_FALSE(TitleCriteria("clean").matches(book));
    EXPECT_FALSE(PriceRangeCriteria(100.0, 499.99).matches(book));

    std::vector<std::unique_ptr<IBookCriteria>> andChildren;
    andChildren.push_back(std::make_unique<TitleCriteria>("Clean"));
    andChildren.push_back(std::make_unique<PriceRangeCriteria>(600.0, 700.0));
    EXPECT_FALSE(AndCriteria(std::move(andChildren)).matches(book));

    std::vector<std::unique_ptr<IBookCriteria>> oneOfBothTrue;
    oneOfBothTrue.push_back(std::make_unique<TitleCriteria>("Clean"));
    oneOfBothTrue.push_back(std::make_unique<PriceRangeCriteria>(400.0, 600.0));
    EXPECT_FALSE(OneOfCriteria(std::move(oneOfBothTrue)).matches(book));

    std::vector<std::unique_ptr<IBookCriteria>> oneOfBothFalse;
    oneOfBothFalse.push_back(std::make_unique<TitleCriteria>("Hobbit"));
    oneOfBothFalse.push_back(std::make_unique<PriceRangeCriteria>(600.0, 700.0));
    EXPECT_FALSE(OneOfCriteria(std::move(oneOfBothFalse)).matches(book));
}

TEST(CriteriaTest_Throw, RejectsInvalidCriteriaArguments) {
    EXPECT_THROW(IsbnCriteria(""), std::invalid_argument);
    EXPECT_THROW(TitleCriteria(""), std::invalid_argument);
    EXPECT_THROW(PriceRangeCriteria(-1.0, 100.0), std::invalid_argument);
    EXPECT_THROW(PriceRangeCriteria(200.0, 100.0), std::invalid_argument);
    EXPECT_THROW(AndCriteria({}), std::invalid_argument);
    EXPECT_THROW(OrCriteria({}), std::invalid_argument);
    EXPECT_THROW(OneOfCriteria({}), std::invalid_argument);
    EXPECT_THROW(NotCriteria(nullptr), std::invalid_argument);

    const repositories::AuthorRepository authors;
    EXPECT_THROW(AuthorCountryCriteria("", authors), std::invalid_argument);
}

}
}
