#include "Nova.hpp"
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/ui/OverlayManager.hpp>

using namespace geode::prelude;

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

        auto menu = CCMenu::create();
        menu->setID("ball-menu"_spr);
        menu->setPosition({ 30.f, CCDirector::get()->getWinSize().height / 2 });
        menu->addChild(button);
        overlay->addChild(menu);
        return true;
    }
};
