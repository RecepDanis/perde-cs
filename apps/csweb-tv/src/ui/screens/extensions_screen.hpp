// SPDX-License-Identifier: GPL-3.0-or-later
//
// Extensions (design 10), like CloudStream's ExtensionsFragment: the repositories added, with how
// many of their plugins are installed; "Add repository" takes a URL, a cloudstreamrepo:// link or a
// shortcode (RepositoryManager.parseRepoUrl); a repository opens its plugin list; removing one
// removes its plugins too. The app ships no repositories and no plugins.
#pragma once

#include "app/router.hpp"
#include "runtime/provider_test.hpp"

#include "wnk/ui/navigation.hpp"

#include <memory>
#include <vector>

namespace csweb::ui {

class PillButton;

class ExtensionsScreen : public wnk::ui::Screen {
 public:
    explicit ExtensionsScreen(app::Services &s);
    void on_show(wnk::ui::Ui &ui) override;

 private:
    void rebuild();
    void open_add(wnk::ui::Ui &ui);
    void confirm_remove(wnk::ui::Ui &ui, const plugins::RepositoryData &repo);

    app::Services &s_;
    wnk::ui::Column *list_ = nullptr;
    wnk::ui::Label *summary_ = nullptr;
    core::Signal::Subscription sub_;
    wnk::async::Lifetime life_;
};

// One repository's plugins (CloudStream's PluginsFragment): install, update, remove, settings.
// Perde: "Try and install" installs the plugins not installed yet one at a time, runs the provider
// test on each (as the test screen does) and removes the ones none of whose providers pass; those
// are remembered and skipped next time (a new version is tried again).
class RepositoryScreen : public wnk::ui::Screen {
 public:
    RepositoryScreen(app::Services &s, plugins::RepositoryData repo);
    void on_show(wnk::ui::Ui &ui) override;

 protected:
    void update(wnk::ui::Ui &ui, float dt) override;

 private:
    enum class Auto { Off, Next, Installing, Loading, Testing, Removing };
    void toggle_auto(wnk::ui::Ui &ui);
    void auto_step(wnk::ui::Ui &ui);
    void auto_remove(bool counted_failed);
    void auto_status();
    Auto auto_ = Auto::Off;
    std::vector<plugins::SitePlugin> auto_queue_;
    size_t auto_index_ = 0;
    std::string auto_id_;  // installed id of the plugin being tried
    double auto_since_ = 0;
    int auto_ok_ = 0, auto_failed_ = 0;
    bool auto_stop_ = false;
    std::vector<std::unique_ptr<runtime::ProviderTest>> auto_tests_;
    PillButton *auto_button_ = nullptr;

    void fetch();
    void rebuild();
    void open_settings(wnk::ui::Ui &ui, const plugins::InstalledPlugin &p);

    app::Services &s_;
    plugins::RepositoryData repo_;
    std::vector<plugins::SitePlugin> plugins_;
    std::string error_;
    bool fetching_ = false;
    std::string busy_;  // plugin being installed or removed
    // Perde: installing moves a plugin to the Installed part at the top (removing, back down); focus
    // then goes to its neighbour in the list it left, so a long list is not scrolled back to the start.
    std::string jump_from_, jump_to_;
    bool jump_was_installed_ = false;
    wnk::ui::Column *list_ = nullptr;
    wnk::ui::Label *status_ = nullptr;
    core::Signal::Subscription sub_;
    wnk::async::Lifetime life_;
};

}  // namespace csweb::ui
