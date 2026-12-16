#pragma once

#include <map>
#include <string>

namespace bookstore::common {

class Attributes {
public:
    void set(const std::string& key, std::string value);
    void set(const std::string& key, int value);
    void set(const std::string& key, double value);

    bool contains(const std::string& key) const;
    std::string getString(const std::string& key) const;
    int getInt(const std::string& key) const;
    double getDouble(const std::string& key) const;

    const std::map<std::string, std::string>& entries() const noexcept;

private:
    std::map<std::string, std::string> values_;
};

}
