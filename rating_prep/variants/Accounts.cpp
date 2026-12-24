#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

class AccountError : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

class InsufficientFinds final : public AccountError {
public:
    using AccountError::AccountError;
};

class Account {
public:
    explicit Account(std::string owner, double initial_balance = 0.0)
        : owner_(std::move(owner)), balance_(initial_balance) {
        if (initial_balance < 0.0) {
            throw std::invalid_argument(
                "Начальный баланс не может быть отрицательным");
        }
    }

    virtual ~Account() = default;

    const std::string& owner() const noexcept {
        return owner_;
    }

    double balance() const noexcept {
        return balance_;
    }

    void deposit(double amount) {
        validate_amount(amount);
        balance_ += amount;
    }

    virtual void withdraw(double amount) {
        validate_amount(amount);

        const double available = available_funds();
        if (amount > available) {
            throw InsufficientFinds(
                "Недостаточно средств для снятия");
        }

        balance_ -= amount;
    }
    virtual void process_month() {}

protected:
    virtual double available_funds() const noexcept {
        return balance_;
    }

private:
    static void validate_amount(double amount) {
        if (amount <= 0.0) {
            throw AccountError(
                "Сумма операции должна быть положительной");
        }
    }

    std::string owner_;
    double balance_;
};

class SavingsAccount final : public Account {
public:
    SavingsAccount(std::string owner,
                   double initial_balance,
                   double monthly_interest_rate)
        : Account(std::move(owner), initial_balance),
          monthly_interest_rate_(monthly_interest_rate) {
        if (monthly_interest_rate < 0.0) {
            throw std::invalid_argument(
                "Ставка не может быть отрицательной");
        }
    }

    void process_month() override {
        if (balance() > 0.0 && monthly_interest_rate_ > 0.0) {
            deposit(balance() * monthly_interest_rate_);
        }
    }

private:
    double monthly_interest_rate_;
};

class CheckingAccount final : public Account {
public:
    using Account::Account;

    void process_month() override {
        withdraw(monthly_fee);
    }

private:
    static constexpr double monthly_fee = 100.0;
};

class CreditAccount final : public Account {
public:
    CreditAccount(std::string owner,
                  double initial_balance,
                  double credit_limit)
        : Account(std::move(owner), initial_balance),
          credit_limit_(credit_limit) {
        if (credit_limit < 0.0) {
            throw std::invalid_argument(
                "Кредитный лимит не может быть отрицательным");
        }
    }

    double credit_limit() const noexcept {
        return credit_limit_;
    }

protected:
    double available_funds() const noexcept override {
        return balance() + credit_limit_;
    }

private:
    double credit_limit_;
};

int main() {
    std::vector<std::unique_ptr<Account>> accounts;

    accounts.push_back(std::make_unique<SavingsAccount>(
        "Накопительный", 1000.0, 0.01));

    accounts.push_back(std::make_unique<CheckingAccount>(
        "Checking", 500.0));

    accounts.push_back(std::make_unique<CreditAccount>(
        "Кредитный", 100.0, 500.0));

    accounts[0]->deposit(500.0);
    accounts[0]->withdraw(200.0);
    accounts[2]->withdraw(550.0);
    for (const auto& account : accounts) {
        account->process_month();
    }
    for (const auto& account : accounts) {
        std::cout << account->owner()
                  << ": " << account->balance() << '\n';
    }

    try {
        accounts[2]->withdraw(100.0);
    } catch (const InsufficientFinds& error) {
        std::cerr << "InsufficientFinds: "
                  << error.what() << '\n';
    }
    try {
        CheckingAccount poor_checking{
            "Checking с малым балансом", 50.0
        };

        poor_checking.process_month();
    } catch (const AccountError& error) {
        std::cerr << "AccountError: "
                  << error.what() << '\n';
    }
    try {
        accounts[1]->deposit(0.0);
    } catch (const std::runtime_error& error) {
        std::cerr << "std::runtime_error: "
                  << error.what() << '\n';
    }
}