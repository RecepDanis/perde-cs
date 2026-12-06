// SPDX-License-Identifier: GPL-3.0-or-later
#include "ui/screens/extensions_screen.hpp"

#include "core/guard.hpp"
#include "plugins/repository.hpp"
#include "plugins/settings_support.hpp"
#include "ui/screens/perde_denenen.hpp"
#include "ui/theme/theme.hpp"
#include "ui/widgets/glass_dialog.hpp"
#include "ui/widgets/pill_button.hpp"

#include "wnk/log.hpp"

#include <algorithm>
#include <random>

namespace csweb::ui {

using namespace wnk::ui;

namespace {
constexpr const char *kCat = "csweb";

// Rows are rebuilt whenever a plugin changes; focus goes back to the row it was on, found by the
// suffix every focusable view of a row shares (".<internal name>").
View *find_by_suffix(View &root, const std::string &suffix) {
    if (root.focusable() && root.name.size() >= suffix.size() &&
        root.name.compare(root.name.size() - suffix.size(), suffix.size(), suffix) == 0) {
        return &root;
    }
    for (const auto &c : root.children()) {
        if (View *v = find_by_suffix(*c, suffix)) return v;
    }
    return nullptr;
}
std::string row_suffix(const std::string &name) {
    const size_t dot = name.find('.', name.find('.') + 1);  // "plugin.<action>.<internal>"
    return dot == std::string::npos ? std::string() : name.substr(dot);
}

Column &page(View &screen, const std::string &title, const std::string &intro) {
    auto &scroll = screen.add<ScrollView>();
    scroll.margin = 160;
    auto &col = scroll.add<Column>(22);
    col.set_padding({theme::kSafeX, 80, theme::kSafeX, 80});
    col.add<Label>(title, TextRole::Title).set_font_size(theme::kDisplay).set_bold(true);
    if (!intro.empty()) col.add<Label>(intro).set_color(theme::kTextSecondary).set_max_lines(3).set_width(Dim::fixed(1400));
    return col;
}

// A row: text block on the left (title, detail lines), buttons on the right.
struct ItemRow {
    wnk::ui::Row *row;
    Column *text;
    wnk::ui::Row *buttons;
};
ItemRow item_row(Column &list, const std::string &title, const std::string &detail) {
    auto &row = list.add<wnk::ui::Row>(20);
    row.set_width(Dim::fill());
    row.set_padding({24, 18, 24, 18});
    row.set_background(theme::kSurface, theme::kRadius);
    row.set_focus_scope();
    auto &text = row.add<Column>(6);
    text.set_width(Dim::fill());
    text.add<Label>(title).set_bold(true);
    if (!detail.empty()) text.add<Label>(detail, TextRole::Small).set_color(theme::kTextMuted).set_max_lines(2);
    auto &buttons = row.add<wnk::ui::Row>(12);
    buttons.set_align(Align::End, Align::Center);
    return {&row, &text, &buttons};
}
}  // namespace

// ---- Extensions ---------------------------------------------------------------------------------------

ExtensionsScreen::ExtensionsScreen(app::Services &s) : Screen("Eklentiler"), s_(s) {
    name = "extensions";
    auto &col = page(*this, "Eklentiler",
                     "Güvendiğin depoları ekle, sonra eklentilerini kur. Eklentiler bu TV'de, "
                     "eklenti motorunun içinde çalışır; uygulama kendisi içerik sunmaz.");
    auto &actions = col.add<wnk::ui::Row>(16);
    actions.add<PillButton>("Depo ekle", "plus", PillButton::Style::Primary, [this](Ui &ui) { open_add(ui); }, 64)
        .name = "extensions.add";
    summary_ = &col.add<Label>("");
    summary_->set_muted(true);
    list_ = &col.add<Column>(14);
    list_->set_width(Dim::fill());
    sub_ = s_.plugins_changed.subscribe([this] { rebuild(); });
}

void ExtensionsScreen::on_show(Ui &ui) {
    Screen::on_show(ui);
    rebuild();
}

void ExtensionsScreen::rebuild() {
    list_->clear_children();
    const auto &repos = s_.plugins->repositories();
    const auto &installed = s_.plugins->installed();
    summary_->set_text(std::to_string(repos.size()) + (repos.size() == 1 ? " depo · " : " depo · ") +
                       std::to_string(installed.size()) + " eklenti kurulu · " +
                       std::to_string(s_.plugins->providers().size()) + " kaynak yüklü" +
                       (s_.plugins->loading() ? " (yükleniyor…)" : ""));
    if (repos.empty()) {
        list_->add<Label>("Henüz depo yok.").set_muted(true);
    }
    for (const auto &r : repos) {
        size_t count = 0;
        for (const auto &p : installed) count += p.repository_url == r.url;
        auto row = item_row(*list_, r.name.empty() ? r.url : r.name,
                            r.url + "  ·  " + std::to_string(count) + " kurulu");
        const plugins::RepositoryData repo = r;
        auto &open = row.buttons->add<PillButton>("Eklentiler", "chevron-right", PillButton::Style::Glass,
                                                  [this, repo](Ui &ui) { s_.router->open_repository(ui, repo); }, 60);
        open.name = "extensions.repo." + r.name;
        row.buttons->add<PillButton>("", "trash", PillButton::Style::Glass, [this, repo](Ui &ui) { confirm_remove(ui, repo); }, 60)
            .accessible_label = "Depoyu kaldır";
    }
    // Plugins whose repository is gone (or that failed to load) stay visible here.
    std::vector<const plugins::InstalledPlugin *> failed;
    for (const auto &p : installed) {
        auto it = s_.plugins->load_errors().find(p.id);
        if (it != s_.plugins->load_errors().end() && !it->second.empty()) failed.push_back(&p);
    }
    if (!failed.empty()) {
        list_->add<Label>("Yüklenemeyen eklentiler").set_bold(true).set_font_size(theme::kHeadline);
        for (const auto *p : failed) {
            item_row(*list_, p->name, s_.plugins->load_errors().at(p->id));
        }
    }
}

void ExtensionsScreen::open_add(Ui &ui) {
    auto d = std::make_unique<GlassDialog>("Depo ekle", "Depo adresi, cloudstreamrepo:// bağlantısı ya da kısa kod.");
    Dialog *dlg = d.get();
    auto &field = d->body().add<TextField>("https://… ya da kısa kod");
    field.set_width(Dim::fixed(800));
    field.name = "extensions.add.url";
    TextField *f = &field;
    auto submit = [this, f](Ui &u) {
        const std::string typed = f->text();
        if (typed.empty()) return;
        u.toast("Depo ekleniyor…", 1500);
        s_.plugins->add_repository(typed, core::guarded(life_.weak(), [this](bool ok, const std::string &error) {
            if (Ui *v = this->ui()) v->toast(ok ? "Depo eklendi" : error, ok ? 2000 : 4000);
            rebuild();
        }));
    };
    field.set_on_submit([submit, dlg](Ui &u, const std::string &) {
        submit(u);
        dlg->dismiss(u);
    });
    d->add_button("Vazgeç");
    d->add_button("Ekle", submit).name = "extensions.add.ok";
    ui.show_dialog(std::move(d));
    ui.focus(f);
}

void ExtensionsScreen::confirm_remove(Ui &ui, const plugins::RepositoryData &repo) {
    auto d = std::make_unique<GlassDialog>("Kaldırılsın mı: " + (repo.name.empty() ? repo.url : repo.name) + "?",
                                      "Kurulu eklentileri de kaldırılır.");
    d->add_button("Vazgeç");
    d->add_button("Kaldır", [this, repo](Ui &) {
        s_.plugins->remove_repository(repo.url, core::guarded(life_.weak(), [this](bool ok, const std::string &error) {
            if (!ok) {
                if (Ui *u = this->ui()) u->toast(error, 4000);
            }
            rebuild();
        }));
    });
    ui.show_dialog(std::move(d));
}

// ---- Repository -----------------------------------------------------------------------------------------

RepositoryScreen::RepositoryScreen(app::Services &s, plugins::RepositoryData repo)
    : Screen(repo.name), s_(s), repo_(std::move(repo)) {
    name = "repository";
    auto &col = page(*this, repo_.name.empty() ? "Depo" : repo_.name, repo_.url);
    auto &bar = col.add<wnk::ui::Row>(16);
    auto_button_ = &bar.add<PillButton>("Dene ve kur", "play", PillButton::Style::Primary,
                                        [this](Ui &ui) { toggle_auto(ui); }, 64);
    auto_button_->name = "repository.auto";
    status_ = &col.add<Label>("Eklentiler yükleniyor…");
    status_->set_muted(true).set_max_lines(3);
    list_ = &col.add<Column>(14);
    list_->set_width(Dim::fill());
    sub_ = s_.plugins_changed.subscribe([this] { rebuild(); });
}

void RepositoryScreen::on_show(Ui &ui) {
    Screen::on_show(ui);
    if (plugins_.empty() && !fetching_) fetch();
}

void RepositoryScreen::fetch() {
    fetching_ = true;
    s_.plugins->fetch_plugins(repo_, core::guarded(life_.weak(), [this](bool ok, const std::string &error,
                                                                         std::vector<plugins::SitePlugin> list) {
        fetching_ = false;
        error_ = ok ? std::string() : error;
        plugins_ = std::move(list);
        std::stable_sort(plugins_.begin(), plugins_.end(),
                         [](const auto &a, const auto &b) { return a.name < b.name; });
        rebuild();
    }));
}

void RepositoryScreen::rebuild() {
    Ui *ui = this->ui();
    std::string focus_suffix;
    if (ui && ui->focused() && list_->is_ancestor_of(ui->focused())) focus_suffix = row_suffix(ui->focused()->name);
    list_->clear_children();
    if (fetching_) return;
    size_t installed_count = 0;
    for (const auto &sp : plugins_) installed_count += s_.plugins->installed_plugin(repo_.url, sp.internal_name) != nullptr;
    status_->set_text(!error_.empty() ? error_
                                      : std::to_string(plugins_.size()) + " eklenti · " + std::to_string(installed_count) +
                                            " kurulu");
    if (auto_ != Auto::Off) auto_status();
    const auto failed_set = settings::get_set(*s_.settings, perde::kFailedKey, {});
    // Installed plugins first, then the rest, each part under a heading and by name: a repository can
    // list dozens of plugins and the few in use should not have to be found among them.
    std::vector<const plugins::SitePlugin *> installed, available;
    for (const auto &sp : plugins_) {
        (s_.plugins->installed_plugin(repo_.url, sp.internal_name) ? installed : available).push_back(&sp);
    }
    if (!jump_from_.empty() &&
        (s_.plugins->installed_plugin(repo_.url, jump_from_) != nullptr) != jump_was_installed_) {
        // The plugin changed part: follow its old neighbour if focus was still on that plugin.
        if (focus_suffix == "." + jump_from_ && !jump_to_.empty()) focus_suffix = "." + jump_to_;
        jump_from_.clear();
        jump_to_.clear();
    }
    // The plugin after this one in its part (else the one before): where focus goes when it leaves.
    auto neighbour = [&installed, &available](size_t k) {
        const bool in_installed = k < installed.size();
        const auto &part = in_installed ? installed : available;
        const size_t i = in_installed ? k : k - installed.size();
        if (i + 1 < part.size()) return part[i + 1]->internal_name;
        return i > 0 ? part[i - 1]->internal_name : std::string();
    };
    auto heading = [this](const std::string &text) {
        list_->add<Label>(text).set_bold(true).set_color(theme::kAccent).set_padding({0, 16, 0, 0});
    };
    for (size_t k = 0; k < installed.size() + available.size(); k++) {
        if (k == 0 && !installed.empty()) heading("Kurulu · " + std::to_string(installed.size()));
        if (k == installed.size() && !available.empty()) heading("Kurulabilir · " + std::to_string(available.size()));
        const plugins::SitePlugin &sp = k < installed.size() ? *installed[k] : *available[k - installed.size()];
        const plugins::InstalledPlugin *ip = s_.plugins->installed_plugin(repo_.url, sp.internal_name);
        std::string detail = "v" + std::to_string(sp.version);
        if (!sp.language.empty()) detail += "  ·  " + sp.language;
        for (const auto &t : sp.tv_types) detail += "  ·  " + t;
        if (sp.disabled()) detail += "  ·  çalışmıyor olarak işaretli";
        if (!ip && failed_set.count(perde::failed_entry(plugins::plugin_id(repo_.url, sp.internal_name), sp.version)))
            detail += "  ·  denendi, çalışmadı";
        if (ip) {
            auto it = s_.plugins->load_errors().find(ip->id);
            if (it != s_.plugins->load_errors().end() && !it->second.empty()) detail += "  ·  yüklenemedi: " + it->second;
            else if (!ip->enabled) detail += "  ·  kapalı";
            else detail += "  ·  kurulu sürüm " + std::to_string(ip->version);
        }
        if (!sp.description.empty()) detail += "\n" + sp.description;
        auto row = item_row(*list_, sp.name.empty() ? sp.internal_name : sp.name, detail);
        const plugins::SitePlugin plugin = sp;
        const std::string next = neighbour(k);
        if (busy_ == sp.internal_name) {
            // Focusable, so focus stays on this row while the work runs.
            row.buttons->add<PillButton>(ip ? "İşleniyor…" : "Kuruluyor…", "", PillButton::Style::Glass, ClickHandler{}, 60)
                .name = "plugin.busy." + sp.internal_name;
            continue;
        }
        auto finish = [this](const char *what) {
            return core::guarded(life_.weak(), [this, what](bool ok, const std::string &error) {
                busy_.clear();
                if (!ok) jump_from_.clear();
                if (Ui *u = this->ui()) u->toast(ok ? std::string(what) : error, ok ? 2000 : 4500);
                rebuild();
            });
        };
        if (!ip) {
            auto &b = row.buttons->add<PillButton>("Kur", "download", PillButton::Style::Glass, [this, plugin, finish, next](Ui &) {
                busy_ = plugin.internal_name;
                jump_from_ = plugin.internal_name;
                jump_to_ = next;
                jump_was_installed_ = false;
                s_.plugins->install(repo_, plugin, finish("Kuruldu"));
                rebuild();
            }, 60);
            b.name = "plugin.install." + sp.internal_name;
            b.set_enabled(!sp.disabled());
            continue;
        }
        if (plugins::is_outdated(sp.version, ip->version)) {
            row.buttons->add<PillButton>("Güncelle", "refresh", PillButton::Style::Glass, [this, plugin, finish](Ui &) {
                busy_ = plugin.internal_name;
                s_.plugins->install(repo_, plugin, finish("Güncellendi"));
                rebuild();
            }, 60).name = "plugin.update." + sp.internal_name;
        }
        const plugins::InstalledPlugin mine = *ip;
        // As CloudStream: a settings button only for a plugin that has settings (set openSettings).
        if (s_.plugins->has_settings(mine.id)) {
            auto &settings = row.buttons->add<PillButton>("", "settings", PillButton::Style::Glass,
                                                          [this, mine](Ui &ui) { open_settings(ui, mine); }, 60);
            settings.accessible_label = "Eklenti ayarları";
            settings.name = "plugin.settings." + sp.internal_name;
        }
        auto &remove = row.buttons->add<PillButton>("", "trash", PillButton::Style::Glass, [this, mine, finish, next](Ui &) {
            busy_ = mine.internal_name;
            jump_from_ = mine.internal_name;
            jump_to_ = next;
            jump_was_installed_ = true;
            s_.plugins->uninstall(mine.id, finish("Kaldırıldı"));
            rebuild();
        }, 60);
        remove.accessible_label = "Eklentiyi kaldır";
        remove.name = "plugin.remove." + sp.internal_name;
    }
    if (ui && !focus_suffix.empty()) {
        if (View *v = find_by_suffix(*list_, focus_suffix)) ui->focus(v);
    }
}

void RepositoryScreen::open_settings(Ui &ui, const plugins::InstalledPlugin &p) {
    // Plugin.openSettings runs in the runtime; its dialogs reach PluginDialogHost. When it ends the
    // plugin is loaded again so what it saved takes effect.
    auto opened = std::make_shared<bool>(false);
    auto none = std::make_shared<bool>(false);  // the plugin has no settings (openSettings is null)
    const std::string id = p.id;
    s_.runtime->request({{"op", "settings"}, {"plugin", s_.plugins->plugin_path(p.id)}},
                        [opened, none](const nlohmann::json &e) {
                            const std::string ev = e.value("event", "");
                            if (ev == "dialog") *opened = true;
                            if (ev == "settings" && e.value("available", false)) *opened = true;
                            if (ev == "unsupported" && e.value("stage", "") == "settings" &&
                                e.value("api", "").find("has no settings") != std::string::npos) {
                                *none = true;
                            }
                        },
                        core::guarded(life_.weak(), [this, opened, none, id](bool ok, const std::string &error) {
                            Ui *u = this->ui();
                            WNK_LOGI(kCat, "plugin settings ended: %s%s", ok ? "ok" : "failed: ",
                                     ok ? "" : *none ? "no settings" : error.c_str());
                            if (!ok && plugins::settings_need_activity(error)) {
                                WNK_LOGW(kCat, "plugin settings: unsupported (needs an Android Activity/fragment)");
                            }
                            if (*none) {
                                if (u) u->toast("Bu eklentinin ayarı yok.");
                                return;
                            }
                            if (!ok && u) u->toast(plugins::settings_failure_message(error), 5000);
                            else if (!*opened && u) u->toast("Bu eklentinin ayarı yok.");
                            if (*opened) {
                                s_.plugins->reload(id);
                                s_.plugin_data->save(s_.ctx->pool());
                            }
                        }));
    ui.toast("Ayarlar açılıyor…", 1200);
}

// ---- Perde: try and install ---------------------------------------------------------------------------

void RepositoryScreen::toggle_auto(Ui &ui) {
    if (auto_ != Auto::Off) {
        auto_stop_ = true;  // after the plugin being tried
        auto_status();
        return;
    }
    if (fetching_) return;
    const auto failed_set = settings::get_set(*s_.settings, perde::kFailedKey, {});
    std::vector<plugins::SitePlugin> queue;
    size_t skipped = 0;
    for (const auto &sp : plugins_) {
        if (sp.disabled() || s_.plugins->installed_plugin(repo_.url, sp.internal_name)) continue;
        if (failed_set.count(perde::failed_entry(plugins::plugin_id(repo_.url, sp.internal_name), sp.version))) {
            skipped++;
            continue;
        }
        queue.push_back(sp);
    }
    if (queue.empty()) {
        ui.toast(skipped ? "Denenecek eklenti kalmadı (" + std::to_string(skipped) + " tanesi daha önce çalışmadı)"
                         : std::string("Denenecek eklenti yok, hepsi kurulu"), 3500);
        return;
    }
    auto d = std::make_unique<GlassDialog>(
        std::to_string(queue.size()) + " eklenti denensin mi?",
        "Her biri sırayla kurulur ve test edilir (ana sayfa, arama, video bağlantısı). Çalışanlar kalır, "
        "çalışmayanlar kaldırılır ve bir daha denenmez. Eklenti başına yaklaşık bir dakika; bu ekran açık kalmalı.");
    d->add_button("Vazgeç");
    d->add_button("Başla", [this, queue](Ui &) {
        auto_queue_ = queue;
        auto_index_ = 0;
        auto_ok_ = auto_failed_ = 0;
        auto_stop_ = false;
        auto_ = Auto::Next;
        auto_status();
    }).name = "repository.auto.ok";
    ui.show_dialog(std::move(d));
}

void RepositoryScreen::update(Ui &ui, float dt) {
    Screen::update(ui, dt);
    if (auto_ != Auto::Off) auto_step(ui);
}

void RepositoryScreen::auto_step(Ui &ui) {
    const double now = ui.now_ms();
    switch (auto_) {
        case Auto::Next: {
            if (auto_stop_ || auto_index_ >= auto_queue_.size()) {
                auto_ = Auto::Off;
                busy_.clear();
                ui.toast("Bitti: " + std::to_string(auto_ok_) + " eklenti kuruldu, " + std::to_string(auto_failed_) +
                             " çalışmadı", 6000);
                WNK_LOGI(kCat, "try and install: %d kept, %d failed", auto_ok_, auto_failed_);
                auto_status();
                rebuild();
                return;
            }
            const plugins::SitePlugin sp = auto_queue_[auto_index_];
            if (s_.plugins->installed_plugin(repo_.url, sp.internal_name)) {  // installed meanwhile
                auto_index_++;
                return;
            }
            auto_id_ = plugins::plugin_id(repo_.url, sp.internal_name);
            busy_ = sp.internal_name;
            auto_ = Auto::Installing;
            auto_since_ = now;
            rebuild();
            s_.plugins->install(repo_, sp, core::guarded(life_.weak(), [this](bool ok, const std::string &error) {
                if (auto_ != Auto::Installing) return;
                if (!ok) {  // nothing was installed
                    WNK_LOGW(kCat, "try and install: %s not installed: %s", auto_id_.c_str(), error.c_str());
                    auto_failed_++;
                    auto_index_++;
                    busy_.clear();
                    auto_ = Auto::Next;
                    return;
                }
                auto_ = Auto::Loading;
                if (Ui *u = this->ui()) auto_since_ = u->now_ms();
                auto_status();
            }));
            return;
        }
        case Auto::Loading: {
            const auto &errors = s_.plugins->load_errors();
            const auto it = errors.find(auto_id_);
            if (it == errors.end()) {
                if (now - auto_since_ > 120000) auto_remove(true);  // never loaded
                return;
            }
            if (!it->second.empty()) {
                auto_remove(true);
                return;
            }
            std::random_device rd;
            auto_tests_.clear();
            for (const auto &p : s_.plugins->providers()) {
                if (perde::file_id(p.plugin) != auto_id_) continue;
                auto_tests_.push_back(std::make_unique<runtime::ProviderTest>(
                    p,
                    [this](nlohmann::json req, runtime::RuntimeClient::EventHandler ev, runtime::RuntimeClient::DoneHandler done) {
                        return s_.runtime->request(std::move(req), std::move(ev), std::move(done));
                    },
                    [this](runtime::RuntimeClient::RequestId id) { s_.runtime->cancel(id); }, [] {}, rd()));
            }
            if (auto_tests_.empty()) {
                auto_remove(true);
                return;
            }
            for (auto &t : auto_tests_) t->start();
            auto_ = Auto::Testing;
            auto_since_ = now;
            auto_status();
            return;
        }
        case Auto::Testing: {
            bool running = false, passed = false;
            for (const auto &t : auto_tests_) {
                running |= t->state() == runtime::ProviderTest::State::Running ||
                           t->state() == runtime::ProviderTest::State::Waiting;
                passed |= t->state() == runtime::ProviderTest::State::Passed;
            }
            if (passed) {  // one working provider is enough to keep the plugin
                for (auto &t : auto_tests_) t->stop();
                auto_tests_.clear();
                auto_ok_++;
                auto_index_++;
                busy_.clear();
                auto_ = Auto::Next;
                rebuild();
                return;
            }
            if (running && now - auto_since_ < 240000) return;
            auto_remove(true);
            return;
        }
        case Auto::Installing:
        case Auto::Removing:
        case Auto::Off:
            return;
    }
}

void RepositoryScreen::auto_remove(bool counted_failed) {
    for (auto &t : auto_tests_) t->stop();
    auto_tests_.clear();
    auto_ = Auto::Removing;
    if (auto_index_ < auto_queue_.size()) perde::mark_failed(*s_.settings, auto_id_, auto_queue_[auto_index_].version);
    auto_status();
    s_.plugins->uninstall(auto_id_, core::guarded(life_.weak(), [this, counted_failed](bool, const std::string &) {
        if (counted_failed) auto_failed_++;
        auto_index_++;
        busy_.clear();
        auto_ = Auto::Next;
        rebuild();
    }));
}

void RepositoryScreen::auto_status() {
    if (!auto_button_) return;
    if (auto_ == Auto::Off) {
        auto_button_->set_text("Dene ve kur");
        auto_button_->set_icon("play");
        return;
    }
    auto_button_->set_text(auto_stop_ ? "Durduruluyor…" : "Durdur");
    auto_button_->set_icon("pause");
    const char *phase = auto_ == Auto::Installing ? "kuruluyor"
                        : auto_ == Auto::Loading  ? "yükleniyor"
                        : auto_ == Auto::Testing  ? "test ediliyor"
                        : auto_ == Auto::Removing ? "çalışmadı, kaldırılıyor"
                                                  : "";
    std::string name;
    if (auto_index_ < auto_queue_.size()) {
        const auto &sp = auto_queue_[auto_index_];
        name = sp.name.empty() ? sp.internal_name : sp.name;
    }
    status_->set_text("Deneniyor " + std::to_string(std::min(auto_index_ + 1, auto_queue_.size())) + "/" +
                      std::to_string(auto_queue_.size()) + (name.empty() ? "" : ": " + name) +
                      (*phase ? std::string(" · ") + phase : std::string()) + "   ·   çalışan " +
                      std::to_string(auto_ok_) + ", çalışmayan " + std::to_string(auto_failed_));
}

}  // namespace csweb::ui
