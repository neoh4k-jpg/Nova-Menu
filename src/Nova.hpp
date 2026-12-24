#pragma once
#include <Geode/Geode.hpp>

namespace nova {
    // La sesion dura hasta que cerras el juego
    inline bool loggedIn = false;

    void openLogin();
    void openMenu();

    inline bool on(char const* key) {
        return loggedIn && geode::Mod::get()->getSavedValue<bool>(key, false);
    }

    inline float speed() {
        if (!loggedIn) return 1.f;
        return static_cast<float>(geode::Mod::get()->getSavedValue<double>("speed", 1.0));
    }

    // Todo lo que da ventaja activa el safe mode
    inline bool cheating() {
        return on("noclip") || on("jumphack") || speed() != 1.f;
    }
}
