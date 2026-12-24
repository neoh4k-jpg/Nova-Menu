#include "Nova.hpp"
#include <Geode/modify/CCScheduler.hpp>
#include <Geode/modify/GameManager.hpp>

using namespace geode::prelude;

class $modify(NovaScheduler, CCScheduler) {
    void update(float dt) {
        CCScheduler::update(dt * nova::speed());
    }
};

class $modify(NovaUnlocks, GameManager) {
    bool isIconUnlocked(int id, IconType type) {
        if (nova::on("icons")) return true;
        return GameManager::isIconUnlocked(id, type);
    }

    bool isColorUnlocked(int id, UnlockType type) {
        if (nova::on("colors")) return true;
        return GameManager::isColorUnlocked(id, type);
    }
};
