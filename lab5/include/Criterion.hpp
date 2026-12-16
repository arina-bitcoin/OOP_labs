#pragma once 

class Criterion {
public:
    virtual ~Criterion() = default;

    virtual bool check(const Product& product) const = 0;
};

class AllCriterion : public Criterion {
public:
    bool check(const Product&) const override {
            return true;
        }
};

class PriceGreaterCriterion : public Criterion {
private:
    std::int64_t limit_;

public:
    explicit PriceGreaterCriterion(std::int64_t limit)
            : limit_(limit) {}
    bool check(const Product& product) const override {
            return product.getCost() > limit_;
        }
};

class PriceLessCriterion : public Criterion {
private:
    std::int64_t limit_;

public:
    explicit PriceLessCriterion(std::int64_t limit)
        : limit_(limit) {}

    bool check(const Product& product) const override {
        return product.getCost() < limit_;
    }
};