#include "Nova.hpp"
#include <Geode/ui/Popup.hpp>

using namespace geode::prelude;

namespace {
    class NovaPopup : public Popup {
        bool init() override {
            if (!Popup::init(280.f, 160.f)) return false;
            this->setTitle("Nova Menu");

            auto toggle = CCMenuItemExt::createTogglerWithStandardSprites(0.8f, [](auto sender) {
                // isToggled() todavia tiene el estado anterior al toque
                Mod::get()->setSavedValue("noclip", !sender->isToggled());
            });
            toggle->toggle(Mod::get()->getSavedValue<bool>("noclip", false));
            m_buttonMenu->addChildAtPosition(toggle, Anchor::Center, { -50.f, 0.f });

            auto label = CCLabelBMFont::create("Noclip", "bigFont.fnt");
            label->setScale(0.6f);
            m_mainLayer->addChildAtPosition(label, Anchor::Center, { 20.f, 0.f });
            return true;
        }

    public:
        static NovaPopup* create() {
            auto popup = new NovaPopup();
            if (popup->init()) {
                popup->autorelease();
                return popup;
            }
            delete popup;
            return nullptr;
        }
    };
}

void nova::openMenu() {
    NovaPopup::create()->show();
}
