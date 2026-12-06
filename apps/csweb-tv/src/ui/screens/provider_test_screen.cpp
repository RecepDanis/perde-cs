// SPDX-License-Identifier: GPL-3.0-or-later
#include "ui/screens/provider_test_screen.hpp"

#include "core/guard.hpp"
#include "ui/screens/perde_denenen.hpp"
#include "ui/theme/theme.hpp"
#include "ui/widgets/glass_dialog.hpp"
#include "ui/widgets/pill_button.hpp"

#include "wnk/log.hpp"
#include "wnk/ui/forms.hpp"

#include <algorithm>
#include <random>

namespace csweb::ui {

using namespace wnk::ui;

namespace {
constexpr const char *kCat = "csweb";
}

ProviderTestScreen::ProviderTestScreen(app::Services &s) : Screen("Eklentileri test et"), s_(s) {
    name = "provider_tests";
    auto &scroll = add<ScrollView>();
    scroll.margin = 160;
    auto &col = scroll.add<Column>(22);
    col.set_padding({theme::kSafeX, 120, theme::kSafeX, 80});
    col.add<Label>("Eklentileri test et", TextRole::Title).set_font_size(theme::kDisplay).set_bold(true);
    auto &intro = col.add<Label>("Her kaynak ana sayfasını yükler, arama yapar, bir sonucu açar ve bağlantılarını getirir ("
                                 "CloudStream'in testi gibi). İnternet kullanır, bir dakika sürebilir.");
    intro.set_muted(true).set_max_lines(2);
    intro.set_width(Dim::fixed(1400));
    auto &bar = col.add<wnk::ui::Row>(24);
    start_ = &bar.add<PillButton>("Başlat", "play", PillButton::Style::Primary, [this](Ui &) {
        if (started_ && std::any_of(tests_.begin(), tests_.end(), [](const auto &t) {
                return t->state() == runtime::ProviderTest::State::Running;
            })) {
            stop();
        } else {
            start();
        }
    }, 64);
    start_->name = "tests.start";
    remove_failed_ = &bar.add<PillButton>("Çalışmayanları kaldır", "trash", PillButton::Style::Glass,
                                          [this](Ui &ui) { confirm_remove_failed(ui); }, 64);
    remove_failed_->name = "tests.remove_failed";
    remove_failed_->set_visible(false);
    summary_ = &bar.add<Label>("");
    summary_->set_align(Align::Start, Align::Center);
    list_ = &col.add<Column>(10);
    list_->set_width(Dim::fixed(1300));
}

ProviderTestScreen::~ProviderTestScreen() { tests_.clear(); }

void ProviderTestScreen::on_show(Ui &ui) {
    Screen::on_show(ui);
    if (!started_) ui.focus(start_);
    refresh();
}

void ProviderTestScreen::start() {
    started_ = true;
    reported_ = false;
    removed_.clear();
    tests_.clear();
    rows_.clear();
    list_->clear_children();
    std::random_device rd;
    for (const auto &p : s_.plugins->providers()) {
        auto t = std::make_unique<runtime::ProviderTest>(
            p,
            [this](nlohmann::json req, runtime::RuntimeClient::EventHandler ev, runtime::RuntimeClient::DoneHandler done) {
                return s_.runtime->request(std::move(req), std::move(ev), std::move(done));
            },
            [this](runtime::RuntimeClient::RequestId id) { s_.runtime->cancel(id); }, [this] { refresh(); }, rd());
        const size_t index = tests_.size();
        auto &row = list_->add<ValueRow>(p.name, "", [this, index](Ui &ui) { show_log(ui, index); });
        row.name = "tests.provider." + std::to_string(index);
        rows_.push_back(&row);
        tests_.push_back(std::move(t));
    }
    for (auto &t : tests_) t->start();
    WNK_LOGI(kCat, "provider tests: %zu providers", tests_.size());
    refresh();
}

void ProviderTestScreen::stop() {
    for (auto &t : tests_) t->stop();
    refresh();
}

void ProviderTestScreen::refresh() {
    size_t passed = 0, failed = 0, running = 0;
    for (size_t i = 0; i < tests_.size(); i++) {
        const auto &t = *tests_[i];
        std::string value = runtime::test_state_name(t.state());
        if (t.state() == runtime::ProviderTest::State::Running && !t.step().empty()) value += " · " + t.step();
        if (removed_.count(perde::file_id(t.provider().plugin))) value += " · eklenti kaldırıldı";
        if (i < rows_.size()) rows_[i]->set_value(value);
        passed += t.state() == runtime::ProviderTest::State::Passed;
        failed += t.state() == runtime::ProviderTest::State::Failed;
        running += t.state() == runtime::ProviderTest::State::Running;
    }
    if (!started_) {
        summary_->set_text(s_.plugins->providers().empty() ? "Yüklü kaynak yok."
                                                           : std::to_string(s_.plugins->providers().size()) + " kaynak yüklü");
    } else {
        summary_->set_text("Geçti " + std::to_string(passed) + "   Kaldı " + std::to_string(failed) + "   Toplam " +
                           std::to_string(tests_.size()));
    }
    start_->set_text(running > 0 ? "Durdur" : started_ ? "Yeniden başlat" : "Başlat");
    start_->set_icon(running > 0 ? "pause" : "play");
    if (remove_failed_) {
        const size_t n = running == 0 && !removing_ ? failed_plugins().size() : 0;
        remove_failed_->set_visible(n > 0);
        remove_failed_->set_text("Çalışmayanları kaldır (" + std::to_string(n) + ")");
    }
    if (started_ && running == 0 && !tests_.empty() && !reported_) {
        reported_ = true;
        for (const auto &t : tests_)
            WNK_LOGI(kCat, "provider test %s: %s", t->provider().name.c_str(), runtime::test_state_name(t->state()));
    }
}

void ProviderTestScreen::show_log(Ui &ui, size_t index) {
    if (index >= tests_.size()) return;
    const auto &t = *tests_[index];
    std::string text;
    for (const auto &l : t.log()) text += std::string(1, l.level) + "  " + l.text + "\n";
    auto d = std::make_unique<GlassDialog>(t.provider().name + " · " + runtime::test_state_name(t.state()));
    auto &view = d->body().add<TextView>(text.empty() ? "Başlamadı." : text, TextRole::Small);
    view.set_width(Dim::fixed(GlassDialog::kContentWidth)).set_height(Dim::fixed(520));
    view.name = "tests.log";
    const std::string id = perde::file_id(t.provider().plugin);
    if (t.state() == runtime::ProviderTest::State::Failed && !removing_ && !removed_.count(id)) {
        d->add_button("Eklentiyi kaldır", [this, id](Ui &) { remove_plugins({id}); });
    }
    d->add_button("Kapat");
    ui.show_dialog(std::move(d));
}

std::vector<std::string> ProviderTestScreen::failed_plugins() const {
    // A plugin can hold several providers: it goes only when none of them passed.
    std::set<std::string> passed, failed;
    for (const auto &t : tests_) {
        const std::string id = perde::file_id(t->provider().plugin);
        if (id.empty() || removed_.count(id)) continue;
        if (t->state() == runtime::ProviderTest::State::Passed) passed.insert(id);
        else if (t->state() == runtime::ProviderTest::State::Failed) failed.insert(id);
    }
    std::vector<std::string> out;
    for (const auto &id : failed) {
        if (passed.count(id)) continue;
        for (const auto &p : s_.plugins->installed()) {
            if (p.id == id) out.push_back(id);
        }
    }
    return out;
}

void ProviderTestScreen::confirm_remove_failed(Ui &ui) {
    const auto ids = failed_plugins();
    if (ids.empty()) return;
    std::string names;
    for (const auto &id : ids) {
        for (const auto &p : s_.plugins->installed()) {
            if (p.id == id) names += (names.empty() ? "" : ", ") + (p.name.empty() ? p.internal_name : p.name);
        }
    }
    auto d = std::make_unique<GlassDialog>(std::to_string(ids.size()) + " eklenti kaldırılsın mı?",
                                           "Testten geçemeyenler: " + names +
                                               ". Sonra depodan yine kurabilirsin.");
    d->add_button("Vazgeç");
    d->add_button("Kaldır", [this, ids](Ui &) { remove_plugins(ids); }).name = "tests.remove_failed.ok";
    ui.show_dialog(std::move(d));
}

void ProviderTestScreen::remove_plugins(std::vector<std::string> ids) {
    // One after another: each uninstall unloads its plugin in the runtime first.
    if (ids.empty()) {
        removing_ = false;
        refresh();
        if (Ui *u = ui()) {
            u->toast("Kaldırıldı", 2000);
            u->focus(start_);
        }
        return;
    }
    removing_ = true;
    const std::string id = ids.back();
    ids.pop_back();
    for (const auto &p : s_.plugins->installed()) {
        if (p.id == id) perde::mark_failed(*s_.settings, p.id, p.version);
    }
    refresh();
    s_.plugins->uninstall(id, core::guarded(life_.weak(), [this, id, ids](bool ok, const std::string &error) {
        if (ok) removed_.insert(id);
        else if (Ui *u = ui()) u->toast(error, 3000);
        remove_plugins(ids);
    }));
}

}  // namespace csweb::ui
