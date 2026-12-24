#include "Nova.hpp"
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

class $modify(NovaSafeLayer, PlayLayer) {
    // Safe mode: si se uso una ventaja, el nivel queda en modo prueba
    // hasta que salis. Apagarla no lo revierte.
    void markUnsafe() {
        if (nova::cheating()) m_isTestMode = true;
    }

    void setupHasCompleted() {
        PlayLayer::setupHasCompleted();
        this->markUnsafe();
        if (nova::on("autopractice")) this->togglePracticeMode(true);
    }

    void destroyPlayer(PlayerObject* player, GameObject* object) {
        this->markUnsafe();
        // El pincho anticheat del juego tiene que seguir funcionando
        if (nova::on("noclip") && object != m_anticheatSpike) return;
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
