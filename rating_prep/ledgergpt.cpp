#include <cassert>
#include <cstddef>
#include <cstdint>
#include <exception>
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept> 
#include <string>
#include <utility>
#include <vector>

class LedgerError : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

class UnknownAccount final : public LedgerError {
public:
    explicit UnknownAccount(const std::string& id)
        : LedgerError("Unknown account: " + id) {}
};

class InsufficientFunds final : public LedgerError {
public:
    InsufficientFunds(const std::string& id, std::int64_t balance, std::int64_t requested)
        : LedgerError("Insufficient funds on '" + id + "': balance=" +
                      std::to_string(balance) + " kop, requested=" +
                      std::to_string(requested) + " kop") {}
};

class Account {
    std::string id_;
    std::int64_t balance_ = 0;

    static void validate_positive_amount(std::int64_t amount) {
        if (amount <= 0) {
            throw LedgerError("Operation amount must be positive (got " +
                              std::to_string(amount) + " kop)");
        }
    }

public:
    explicit Account(std::string id, std::int64_t initial_balance = 0)
        : id_(std::move(id)), balance_(initial_balance) {
        if (id_.empty()) {
            throw LedgerError("Account id must not be empty");
        }
        if (initial_balance < 0) {
            throw LedgerError("Initial balance must not be negative");
        }
    }

    ~Account() noexcept = default;

    const std::string& id() const noexcept { return id_; }
    std::int64_t balance() const noexcept { return balance_; }

    void deposit(std::int64_t amount) {
        validate_positive_amount(amount);
        if (balance_ > std::numeric_limits<std::int64_t>::max() - amount) {
            throw LedgerError("Balance overflow on account '" + id_ + "'");
        }
        balance_ += amount;
    }

    void withdraw(std::int64_t amount) {
        validate_positive_amount(amount);
        if (amount > balance_) {
            throw InsufficientFunds(id_, balance_, amount);
        }
        balance_ -= amount;
    }

    void swap(Account& other) noexcept {
        using std::swap;
        swap(id_, other.id_);
        swap(balance_, other.balance_);
    }

    friend void swap(Account& a, Account& b) noexcept {
        a.swap(b);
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
            if (acc.id() == id) {
                return acc;
            }
        }
        throw UnknownAccount(id);
    }

    const Account& find_account(const std::string& id) const {
        for (const auto& acc : accounts_) {
            if (acc.id() == id) {
                return acc;
            }
        }
        throw UnknownAccount(id);
    }

public:
    Ledger() = default;
    Ledger(const Ledger&) = default;
    Ledger& operator=(const Ledger&) = default;
    Ledger(Ledger&&) noexcept = default;
    Ledger& operator=(Ledger&&) noexcept = default;
    ~Ledger() noexcept = default;

    void swap(Ledger& other) noexcept {
        accounts_.swap(other.accounts_);
    }

    friend void swap(Ledger& a, Ledger& b) noexcept {
        a.swap(b);
    }

    void add_account(Account account) {
        for (const auto& existing : accounts_) {
            if (existing.id() == account.id()) {
                throw LedgerError("Account already exists: " + account.id());
            }
        }
        accounts_.push_back(std::move(account));
    }

    std::int64_t balance_of(const std::string& id) const {
        return find_account(id).balance();
    }

    void transfer(const std::string& from, const std::string& to, std::int64_t amount) {
        if (from == to) {
            throw LedgerError("Self-transfer is not allowed for account '" + from + "'");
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

    void apply_batch(const std::vector<TransferCommand>& commands) {
        Ledger temp(*this);
        for (const auto& cmd : commands) {
            temp.transfer(cmd.from, cmd.to, cmd.amount);
        }
        swap(temp);
    }

    void import_batch(const std::vector<std::string>& lines) {
        try {
            std::vector<TransferCommand> parsed;
            parsed.reserve(lines.size());

            for (std::size_t i = 0; i < lines.size(); ++i) {
                std::istringstream iss(lines[i]);
                TransferCommand cmd;
                if (!(iss >> cmd.from >> cmd.to >> cmd.amount)) {
                    throw std::invalid_argument(
                        "Invalid record at line " + std::to_string(i + 1) + ": '" + lines[i] + "'");
                }
                std::string extra;
                if (iss >> extra) {
                    throw std::invalid_argument(
                        "Extra token '" + extra + "' at line " + std::to_string(i + 1));
                }
                parsed.push_back(std::move(cmd));
            }

            apply_batch(parsed);
        } catch (...) {
            std::throw_with_nested(LedgerError("Failed to import ledger batch"));
        }
    }
};

void print_exception_chain(const std::exception& e, std::size_t depth = 0) {
    std::cerr << std::string(depth * 2, ' ') << "- " << e.what() << '\n';
    try {
        std::rethrow_if_nested(e);
    } catch (const std::exception& nested) {
        print_exception_chain(nested, depth + 1);
    } catch (...) {
        std::cerr << std::string((depth + 1) * 2, ' ') << "- <unknown nested exception>\n";
    }
}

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
    } catch (const InsufficientFunds& e) {
        std::cout << "2. InsufficientFunds: " << e.what() << '\n';
        assert(ledger.balance_of("carol") == 500);
        assert(ledger.balance_of("alice") == 6950);
    }

    // 3. Неизвестный счёт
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

    // 5. Печать цепочки вложенных исключений
    try {
        ledger.import_batch({
            "alice bob 500",
            "alice bad_amount"
        });
        assert(false);
    } catch (const LedgerError& e) {
        std::cerr << "5. Nested exception chain:\n";
        print_exception_chain(e);
    }

    // 6. Сохранение и повторный выброс исключения через std::exception_ptr
    std::exception_ptr saved;
    try {
        ledger.transfer("carol", "bob", 5000);
    } catch (...) {
        saved = std::current_exception();
    }

    assert(saved != nullptr);
    try {
        std::rethrow_exception(saved);
        assert(false);
    } catch (const InsufficientFunds& e) {
        std::cout << "6. Rethrown via exception_ptr: " << e.what() << '\n';
    }
}
