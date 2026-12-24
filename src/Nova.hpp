#pragma once
#include <Geode/Geode.hpp>

namespace nova {
    // La sesion dura hasta que cerras el juego
    inline bool loggedIn = false;

    void openLogin();
    void openMenu();

    inline bool noclipOn() {
        return loggedIn && geode::Mod::get()->getSavedValue<bool>("noclip", false);
    }
}
