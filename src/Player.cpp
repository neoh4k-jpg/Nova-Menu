#include "Nova.hpp"
#include <Geode/modify/PlayerObject.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

class $modify(NovaPlayer, PlayerObject) {
    bool pushButton(PlayerButton button) {
        if (nova::on("jumphack") && button == PlayerButton::Jump) m_isOnGround = true;
        return PlayerObject::pushButton(button);
    }

    void playDeathEffect() {
        if (nova::on("nodeath")) return;
        PlayerObject::playDeathEffect();
    }
};

class $modify(NovaVisualLayer, PlayLayer) {
    struct Fields {
        bool hidden = false;
        bool noWave = false;
    };

    void postUpdate(float dt) {
        PlayLayer::postUpdate(dt);

        bool hide = nova::on("hideplayer");
        if (hide || m_fields->hidden) {
            if (m_player1) m_player1->setVisible(!hide);
            m_fields->hidden = hide;
        }

        bool noWave = nova::on("nowave");
        if (noWave || m_fields->noWave) {
            if (m_player1 && m_player1->m_waveTrail) m_player1->m_waveTrail->setVisible(!noWave);
            m_fields->noWave = noWave;
        }
    }
};
