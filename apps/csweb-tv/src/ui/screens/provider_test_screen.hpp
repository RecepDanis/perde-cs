// SPDX-License-Identifier: GPL-3.0-or-later
//
// Test extensions (CloudStream's TestFragment): every loaded provider goes through the home page,
// search, load and loadLinks with its plugin's own code (runtime/provider_test.hpp), all at once.
// The header counts passed and failed providers; a provider's row opens its log. Start runs the tests
// again, Stop cancels them.
// Perde: a failed provider's log offers to remove its plugin, and "Remove the failed" removes, after
// asking, every plugin none of whose providers passed (they are remembered as not working).
#pragma once

#include "app/router.hpp"
#include "runtime/provider_test.hpp"

#include "wnk/ui/navigation.hpp"

#include <memory>
#include <set>
#include <string>
#include <vector>

namespace wnk::ui {
class ValueRow;
}

namespace csweb::ui {

class PillButton;

class ProviderTestScreen : public wnk::ui::Screen {
 public:
    explicit ProviderTestScreen(app::Services &s);
    ~ProviderTestScreen() override;
    void on_show(wnk::ui::Ui &ui) override;

 private:
    void start();
    void stop();
    void refresh();
    void show_log(wnk::ui::Ui &ui, size_t index);
    std::vector<std::string> failed_plugins() const;  // ids: plugins with no passed provider
    void confirm_remove_failed(wnk::ui::Ui &ui);
    void remove_plugins(std::vector<std::string> ids);

    app::Services &s_;
    std::vector<std::unique_ptr<runtime::ProviderTest>> tests_;
    std::vector<wnk::ui::ValueRow *> rows_;
    wnk::ui::Label *summary_ = nullptr;
    wnk::ui::Column *list_ = nullptr;
    PillButton *start_ = nullptr;
    PillButton *remove_failed_ = nullptr;
    std::set<std::string> removed_;  // plugin ids removed here
    bool removing_ = false;
    bool started_ = false;
    bool reported_ = false;  // results logged once all have finished
    wnk::async::Lifetime life_;
};

}  // namespace csweb::ui
