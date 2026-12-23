// Создайте классы Account и Ledger. Баланс храните в целых копейках.
// Требования

// Account содержит идентификатор и неотрицательный баланс.
// deposit() и withdraw() проверяют сумму и переполнение.
// Создать иерархию:
// LedgerError : std::runtime_error;
// UnknownAccount;
// InsufficientFunds.
// Ledger::transfer(from, to, amount) выполняет перевод только целиком.
// При любой ошибке балансы обоих счетов должны остаться прежними — строгая гарантия.
// Ledger::apply_batch() применяет группу операций через временную копию и noexcept-обмен.
// Деструкторы и swap не бросают исключений.
// Ошибку низкого уровня при импорте вкладывать в ошибку верхнего уровня через throw_with_nested.
// Продемонстрировать exception_ptr: сохранить исключение операции и повторно бросить его в другом месте.
// В main

// успешный перевод;
// недостаток средств;
// неизвестный счёт;
// частично подготовленный пакет, после ошибки которого весь Ledger остался прежним;
// печать цепочки вложенных исключений.


#include <cassert>
#include <cstdint>
#include <exception>
#include <iomanip>
#include <iostream>
#include <limits>
#include <map>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

class Account {
    std::string id_;
    std::int64_t balance_ = 0;

    static void validate_positive_amount(std::int64_t amount) {
        if (amount < 0) {
            throw std::invalid_argument("Operation amount must be positive (got " +
                              std::to_string(amount) + " kop)");
        }
    }
public:
    explicit Account(std::string id, std::int64_t initial_balance = 0)
        : id_(id), balance_(initial_balance) {
        if (id_.empty()) {
            throw std::invalid_argument("Account id must not be empty");
        }
        if (initial_balance < 0) {
            throw std::invalid_argument("Initial balance must not be negative");
        }
    }
    ~Account() noexcept = default;

    const std::string& id() const noexcept { return id_; }
    std::int64_t balance() const noexcept { return balance_; }

    void deposit(std::int64_t amount) {
        validate_positive_amount(amount);
        if (balance_ > std::numeric_limits<std::int64_t>::max() - amount) {
            throw std::invalid_argument("Balance overflow on account '" + id_ + "'");
        }
        balance_ += amount;
    }

    void withdraw(std::int64_t amount) {
        validate_positive_amount(amount);
        if (amount > balance_) {
            throw std::invalid_argument("Not enough money on balance");
        }
        balance_ -= amount;
    }

    void swap(Account& other) noexcept {
        using std::swap;
        swap(id_, other.id_);
        swap(balance_, other.balance_);
    }

};


struct TransferCommand {
    std::string from;
    std::string to;
    std::int64_t amount = 0;
};


class Ledger {
    std::vector<Account> accounts_;
    Account& find_account(const std::string& id) {
        for (auto& acc : accounts_) {
            if (acc.id()== id) {
                return acc;
            }
        }
        throw std::invalid_argument("Didnt find in registered accounts");
    }
    const Account& find_account(const std::string& id) const {
        for (const auto& acc : accounts_) {
            if (acc.id()== id) {
                return acc;
            }
        }
        throw std::invalid_argument("Didnt find in registered accounts");
    }
public:
    Ledger() = default;
    Ledger(const Ledger&) = default;
    Ledger& operator=(const Ledger&) = default;
    Ledger(Ledger&&) noexcept = default;
    Ledger& operator=(Ledger&&) noexcept = default;
    ~Ledger() noexcept = default;

    void add_account(Account account) {
        for (const auto& existing : accounts_) {
            if (existing.id() == account.id()) {
                throw std::invalid_argument("Can not add existing account");
            }
        }
        accounts_.push_back(std::move(account));
    }

    std::int64_t balance_of(const std::string& id) const {
        return find_account(id).balance();
    }

    void transfer(const std::string& from, const std::string& to, std::int64_t amount) {
        if (from == to) {
            throw std::invalid_argument("Self-transfer is not allowed for account '" + from + "'");
        }
        Account& src = find_account(from);
        Account& dst = find_account(to);

        Account next_src = src;
        Account next_dst = dst;
        next_src.withdraw(amount);
        next_dst.deposit(amount);

        src.swap(next_src);
        dst.swap(next_dst);
    }

};



int main() {
    Ledger ledger;
    ledger.add_account(Account("alice", 10000));
    ledger.add_account(Account("bob", 2500));
    ledger.add_account(Account("carol", 500));

    // 1. Успешный перевод
    ledger.transfer("alice", "bob", 3050);
    assert(ledger.balance_of("alice") == 6950);
    assert(ledger.balance_of("bob") == 5550);
    std::cout << "1. Transfer OK: alice=" << ledger.balance_of("alice")
              << " kop, bob=" << ledger.balance_of("bob") << " kop\n";

    // 2. Недостаток средств
    try {
        ledger.transfer("carol", "alice", 1000);
        assert(false);
    } catch (...) {
        std::cout << "2. InsufficientFunds: " << e.what() << '\n';
        assert(ledger.balance_of("carol") == 500);
        assert(ledger.balance_of("alice") == 6950);
    }
    try {
        ledger.transfer("alice", "unknown", 100);
        assert(false);
    } catch (const UnknownAccount& e) {
        std::cout << "3. UnknownAccount: " << e.what() << '\n';
        assert(ledger.balance_of("alice") == 6950);
    }

    // 4. Частично подготовленный пакет: первая операция валидна, вторая падает
    const std::int64_t alice_before = ledger.balance_of("alice");
    const std::int64_t bob_before = ledger.balance_of("bob");
    const std::int64_t carol_before = ledger.balance_of("carol");
    try {
        ledger.apply_batch({
            {"alice", "bob", 1000},
            {"carol", "alice", 99999}
        });
        assert(false);
    } catch (const LedgerError& e) {
        std::cout << "4. Batch rolled back: " << e.what() << '\n';
        assert(ledger.balance_of("alice") == alice_before);
        assert(ledger.balance_of("bob") == bob_before);
        assert(ledger.balance_of("carol") == carol_before);
    }
}