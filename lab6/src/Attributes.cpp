#include "common/Attributes.hpp"

#include <cmath>
#include <cstddef>
#include <iomanip>
#include <locale>
#include <sstream>
#include <stdexcept>
#include <utility>

namespace bookstore::common {
namespace {

std::string formatDouble(double value) {
    std::string text;

    for (int precision = 15; precision <= 17; ++precision) {
        std::ostringstream out;
        out.imbue(std::locale::classic());
        out << std::setprecision(precision) << value;
        text = out.str();

        if (std::stod(text) == value) {
            break;
        }
    }

    return text;
}

}

void Attributes::set(const std::string& key, std::string value) {
    values_[key] = std::move(value);
}

void Attributes::set(const std::string& key, int value) {
    values_[key] = std::to_string(value);
}

void Attributes::set(const std::string& key, double value) {
    values_[key] = formatDouble(value);
}

std::string Attributes::getString(const std::string& key) const {
    const auto it = values_.find(key);

    if (it == values_.end()) {
        throw std::invalid_argument("Missing attribute: " + key);
    }

    return it->second;
}

int Attributes::getInt(const std::string& key) const {
    const std::string raw = getString(key);

    try {
        std::size_t pos = 0;
        const int value = std::stoi(raw, &pos);

        if (pos != raw.size()) {
            throw std::invalid_argument("Trailing characters");
        }

        return value;
    } catch (const std::exception&) {
        throw std::invalid_argument("Invalid integer value for attribute: " + key);
    }
}

double Attributes::getDouble(const std::string& key) const {
    const std::string raw = getString(key);

    try {
        std::size_t pos = 0;
        const double value = std::stod(raw, &pos);

        if (pos != raw.size() || !std::isfinite(value)) {
            throw std::invalid_argument("Invalid double value");
        }

        return value;
    } catch (const std::exception&) {
        throw std::invalid_argument("Invalid double value for attribute: " + key);
    }
}

const std::map<std::string, std::string>& Attributes::entries() const noexcept {
    return values_;
}

}
