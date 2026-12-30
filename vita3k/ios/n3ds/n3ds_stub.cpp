// Vita3K emulator project
// Copyright (C) 2026 Vita3K team
//
// This program is free software; you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation; either version 2 of the License, or
// (at your option) any later version.
//
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU General Public License for more details.
//
// You should have received a copy of the GNU General Public License along
// with this program; if not, write to the Free Software Foundation, Inc.,
// 51 Franklin Street, Fifth Floor, Boston, MA 02110-1301 USA.

// Builds without the Azahar 3DS core: keeps every symbol the app links against, reports 3DS as
// unavailable, and turns 3DS imports away with a clear message. The PS Vita side is unaffected.

#include "n3ds.h"

#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <functional>
#include <iterator>
#include <string>

namespace {

constexpr const char *unavailable = "3DS support is not included in this build.";

char *duplicate(const std::string &text) {
    char *out = static_cast<char *>(std::malloc(text.size() + 1));
    if (out)
        std::memcpy(out, text.c_str(), text.size() + 1);
    return out;
}

void set_message(char **message, const char *text) {
    if (message)
        *message = duplicate(text);
}

bool has_3ds_extension(const std::filesystem::path &path) {
    std::string ext = path.extension().string();
    std::transform(ext.begin(), ext.end(), ext.begin(), [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    static const char *extensions[] = { ".3ds", ".cci", ".cxi", ".cia", ".3dsx", ".zcci", ".zcxi", ".zcia", ".z3dsx", ".z3ds" };
    return std::any_of(std::begin(extensions), std::end(extensions), [&](const char *known) { return ext == known; });
}

} // namespace

namespace n3ds {

bool is_3ds_file(const std::filesystem::path &path) {
    return has_3ds_extension(path);
}

bool import_file(const std::filesystem::path &, const std::function<void(float)> &, std::string &result) {
    result = unavailable;
    return false;
}

bool import_nand(const std::filesystem::path &, std::string &message) {
    message = unavailable;
    return false;
}

} // namespace n3ds

extern "C" {

bool v3k_n3ds_available(void) {
    return false;
}

char *v3k_n3ds_import_nand(const char *path) {
    std::string message;
    if (path)
        n3ds::import_nand(path, message);
    return duplicate(message.empty() ? unavailable : message);
}

char *v3k_n3ds_status(void) {
    return duplicate(unavailable);
}

char *v3k_n3ds_apps_json(void) {
    return duplicate("");
}

bool v3k_n3ds_remove(const char *id) {
    (void)id;
    return false;
}

bool v3k_n3ds_add_artic(const char *address, char **message) {
    (void)address;
    set_message(message, unavailable);
    return false;
}

bool v3k_n3ds_fetch_art(void) {
    return false;
}

char *v3k_n3ds_game_path(const char *id) {
    (void)id;
    return nullptr;
}

bool v3k_n3ds_import_keys(const char *path, char **message) {
    (void)path;
    set_message(message, unavailable);
    return false;
}

char *v3k_n3ds_keys_json(void) {
    return duplicate(R"({"aesKeys":false,"ncch":false,"ticket":false,"seeds":0,"summary":""})");
}

bool v3k_n3ds_remove_keys(void) {
    return false;
}

void v3k_n3ds_set_setting(const char *key, const char *value) {
    (void)key;
    (void)value;
}

void v3k_n3ds_apply_setting(const char *key, const char *value) {
    (void)key;
    (void)value;
}

void v3k_n3ds_clear_shader_cache(void) {
}

char *v3k_n3ds_game_setting(const char *id, const char *key) {
    (void)id;
    (void)key;
    return nullptr;
}

void v3k_n3ds_set_game_setting(const char *id, const char *key, const char *value) {
    (void)id;
    (void)key;
    (void)value;
}

int v3k_n3ds_game_setting_count(const char *id) {
    (void)id;
    return 0;
}

void v3k_n3ds_reset_game_settings(const char *id) {
    (void)id;
}

bool v3k_n3ds_boot(const char *id, void *metal_layer, int width, int height, float scale, bool portrait,
    v3k_n3ds_event_fn events, void *context) {
    (void)id;
    (void)metal_layer;
    (void)width;
    (void)height;
    (void)scale;
    (void)portrait;
    (void)events;
    (void)context;
    return false;
}

void v3k_n3ds_surface_changed(int width, int height, float scale, bool portrait) {
    (void)width;
    (void)height;
    (void)scale;
    (void)portrait;
}

void v3k_n3ds_set_paused(bool paused) {
    (void)paused;
}

void v3k_n3ds_stop(void) {
}

bool v3k_n3ds_running(void) {
    return false;
}

void v3k_n3ds_perf(double *fps, double *speed) {
    if (fps)
        *fps = 0.0;
    if (speed)
        *speed = 0.0;
}

void v3k_n3ds_keyboard_result(const char *text, int button) {
    (void)text;
    (void)button;
}

void v3k_n3ds_set_buttons(uint32_t mask) {
    (void)mask;
}

void v3k_n3ds_set_stick(int stick, float x, float y) {
    (void)stick;
    (void)x;
    (void)y;
}

void v3k_n3ds_touch(int phase, float x, float y) {
    (void)phase;
    (void)x;
    (void)y;
}

void v3k_n3ds_set_motion(float gx, float gy, float gz, float ax, float ay, float az) {
    (void)gx;
    (void)gy;
    (void)gz;
    (void)ax;
    (void)ay;
    (void)az;
}

char *v3k_n3ds_rewind_points_json(void) {
    return duplicate("[]");
}

bool v3k_n3ds_rewind(int index) {
    (void)index;
    return false;
}

void v3k_n3ds_set_tv(void *layer, int width, int height, float scale) {
    (void)layer;
    (void)width;
    (void)height;
    (void)scale;
}

void v3k_n3ds_set_fast_forward(bool on, int percent) {
    (void)on;
    (void)percent;
}

bool v3k_n3ds_save_state(int slot) {
    (void)slot;
    return false;
}

bool v3k_n3ds_load_state(int slot) {
    (void)slot;
    return false;
}

char *v3k_n3ds_save_states_json(void) {
    return duplicate("[]");
}

char *v3k_n3ds_net_host(const char *nickname, int port, const char *password, const char *room_name, int max_players) {
    (void)nickname;
    (void)port;
    (void)password;
    (void)room_name;
    (void)max_players;
    return duplicate("network");
}

char *v3k_n3ds_net_join(const char *nickname, const char *address, int port, const char *password) {
    (void)nickname;
    (void)address;
    (void)port;
    (void)password;
    return duplicate("network");
}

void v3k_n3ds_net_leave(void) {
}

void v3k_n3ds_net_chat(const char *message) {
    (void)message;
}

char *v3k_n3ds_net_status_json(unsigned after_event) {
    (void)after_event;
    return duplicate(R"({"state":"idle","hosting":false,"room":"","slots":0,"members":[],"error":"","events":[]})");
}

char *v3k_n3ds_save_folder(const char *id) {
    (void)id;
    return nullptr;
}

char *v3k_n3ds_extras_json(const char *id) {
    (void)id;
    return duplicate(R"({"update":false,"dlc":false,"updateBytes":0,"dlcBytes":0})");
}

bool v3k_n3ds_remove_extra(const char *id, bool dlc) {
    (void)id;
    (void)dlc;
    return false;
}

char *v3k_n3ds_user_folder(void) {
    return duplicate("");
}

char *v3k_n3ds_info_json(const char *id) {
    (void)id;
    return duplicate("{}");
}

bool v3k_n3ds_rename(const char *id, const char *title) {
    (void)id;
    (void)title;
    return false;
}

bool v3k_n3ds_set_art(const char *id, const void *data, size_t size) {
    (void)id;
    (void)data;
    (void)size;
    return false;
}

char *v3k_n3ds_games_without_art_json(void) {
    return duplicate("[]");
}

int v3k_n3ds_convert(const char *id, bool compress, void (*progress)(void *context, uint64_t done, uint64_t total), void *context,
    char **message) {
    (void)id;
    (void)compress;
    (void)progress;
    (void)context;
    set_message(message, unavailable);
    return 4;
}

void v3k_n3ds_session_ended(const char *id, double seconds) {
    (void)id;
    (void)seconds;
}

void v3k_n3ds_add_play_time(const char *id, double seconds) {
    (void)id;
    (void)seconds;
}

} // extern "C"
