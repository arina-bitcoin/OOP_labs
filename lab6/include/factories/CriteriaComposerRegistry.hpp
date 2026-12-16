#pragma once

#include "factories/ICriteriaComposer.hpp"

#include <map>
#include <memory>
#include <string>
#include <vector>

namespace bookstore::factories {

class CriteriaComposerRegistry : public ICriteriaComposerCatalog {
private:
    std::map<std::string, std::unique_ptr<ICriteriaComposer>> composers_;

public:
    void registerComposer(std::string mode, std::unique_ptr<ICriteriaComposer> composer);

    bool hasComposer(const std::string& mode) const override;
    std::vector<std::string> registeredModes() const override;
    const ICriteriaComposer& composerFor(const std::string& mode) const override;
};

}
