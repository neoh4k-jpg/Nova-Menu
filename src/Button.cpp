#include "Nova.hpp"
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/ui/OverlayManager.hpp>
#include <algorithm>

using namespace geode::prelude;

namespace {
    // Menu con un solo boton: un toque lo abre, arrastrar lo mueve
    class DragMenu : public CCMenu {
        CCNode* m_ball = nullptr;
        CCPoint m_start;
        CCPoint m_offset;
        bool m_dragging = false;

        bool ccTouchBegan(CCTouch* touch, CCEvent* event) override {
            if (!CCMenu::ccTouchBegan(touch, event)) return false;
            m_start = touch->getLocation();
            m_offset = m_ball->getPosition() - m_start;
            m_dragging = false;
            return true;
        }

        void ccTouchMoved(CCTouch* touch, CCEvent*) override {
            auto location = touch->getLocation();
            // Margen para que un toque con el dedo tembloroso no cuente como arrastre
            if (!m_dragging && ccpDistance(location, m_start) < 8.f) return;
            m_dragging = true;

            auto size = CCDirector::get()->getWinSize();
            auto target = location + m_offset;
            m_ball->setPosition({
                std::clamp(target.x, 25.f, size.width - 25.f),
                std::clamp(target.y, 25.f, size.height - 25.f)
            });
        }

        void ccTouchEnded(CCTouch* touch, CCEvent* event) override {
            if (!m_dragging) return CCMenu::ccTouchEnded(touch, event);

            if (m_pSelectedItem) m_pSelectedItem->unselected();
            m_eState = kCCMenuStateWaiting;
            Mod::get()->setSavedValue("ball-x", static_cast<double>(m_ball->getPositionX()));
            Mod::get()->setSavedValue("ball-y", static_cast<double>(m_ball->getPositionY()));
        }

    public:
        static DragMenu* create(CCMenuItem* ball) {
            auto menu = new DragMenu();
            if (menu->init()) {
                menu->autorelease();
                menu->m_ball = ball;
                menu->addChild(ball);
                return menu;
            }
            delete menu;
            return nullptr;
        }
    };
}

class $modify(MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;

        // La bolita vive en la capa superior: se agrega una sola vez
        auto overlay = OverlayManager::get();
        if (overlay->getChildByID("ball-menu"_spr)) return true;

        auto sprite = CCSprite::create("ball.png"_spr);
        if (!sprite) return true;

        auto button = CCMenuItemExt::createSpriteExtra(sprite, [](auto) {
            if (nova::loggedIn) nova::openMenu();
            else nova::openLogin();
        });

        auto size = CCDirector::get()->getWinSize();
        button->setPosition({
            static_cast<float>(Mod::get()->getSavedValue<double>("ball-x", 30.0)),
            static_cast<float>(Mod::get()->getSavedValue<double>("ball-y", size.height / 2))
        });

        auto menu = DragMenu::create(button);
        menu->setID("ball-menu"_spr);
        menu->setPosition({ 0.f, 0.f });
        overlay->addChild(menu);
        return true;
    }
};
