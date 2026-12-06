// SPDX-License-Identifier: GPL-3.0-or-later
//
// Perde: plugins that were tested and did not work (by the test screen or the repository's "Try and
// install"), remembered per plugin version so a later "Try and install" skips them; a new version of
// the plugin is tried again.
#pragma once

#include "settings/preferences.hpp"
#include "settings/settings_store.hpp"

#include <string>

namespace csweb::ui::perde {

inline constexpr const char *kFailedKey = "perde_calismayan";

// The installed plugin id of a provider (the runtime names the plugin file "<id>.cs3").
inline std::string file_id(const std::string &path) {
    const size_t slash = path.find_last_of('/');
    std::string name = slash == std::string::npos ? path : path.substr(slash + 1);
    const size_t dot = name.rfind(".cs3");
    return dot == std::string::npos ? name : name.substr(0, dot);
}

inline std::string failed_entry(const std::string &id, int version) { return id + "@" + std::to_string(version); }

inline bool is_failed(const settings::SettingsStore &s, const std::string &id, int version) {
    return settings::get_set(s, kFailedKey, {}).count(failed_entry(id, version)) > 0;
}

inline void mark_failed(settings::SettingsStore &s, const std::string &id, int version) {
    auto set = settings::get_set(s, kFailedKey, {});
    set.insert(failed_entry(id, version));
    settings::put_set(s, kFailedKey, set);
}

}  // namespace csweb::ui::perde
