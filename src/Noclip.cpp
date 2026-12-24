#include "Nova.hpp"
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

class $modify(PlayLayer) {
    // Safe mode: si se uso noclip, el nivel queda en modo prueba
    // hasta que salis. Apagar el noclip no lo revierte.
    void markUnsafe() {
        if (nova::noclipOn()) m_isTestMode = true;
    }

    void destroyPlayer(PlayerObject* player, GameObject* object) {
        this->markUnsafe();
        // El pincho anticheat del juego tiene que seguir funcionando
        if (nova::noclipOn() && object != m_anticheatSpike) return;
        PlayLayer::destroyPlayer(player, object);
    }

    void postUpdate(float dt) {
        this->markUnsafe();
        PlayLayer::postUpdate(dt);
    }

    void levelComplete() {
        this->markUnsafe();
        PlayLayer::levelComplete();
    }
};
