#include "Nova.hpp"
#include <Geode/ui/Popup.hpp>
#include <Geode/ui/TextInput.hpp>
#include <Geode/ui/Notification.hpp>

using namespace geode::prelude;

namespace {
    class LoginPopup : public Popup {
        TextInput* m_name = nullptr;
        TextInput* m_key = nullptr;

        bool init() override {
            if (!Popup::init(260.f, 180.f)) return false;
            this->setTitle("Nova Menu");

            m_name = TextInput::create(180.f, "Nombre");
            m_key = TextInput::create(180.f, "Key");
            m_key->setPasswordMode(true);
            m_mainLayer->addChildAtPosition(m_name, Anchor::Center, { 0.f, 25.f });
            m_mainLayer->addChildAtPosition(m_key, Anchor::Center, { 0.f, -15.f });

            auto enter = CCMenuItemExt::createSpriteExtra(
                ButtonSprite::create("Entrar"),
                [this](auto) { this->tryLogin(); }
            );
            m_buttonMenu->addChildAtPosition(enter, Anchor::Bottom, { 0.f, 28.f });
            return true;
        }

        void tryLogin() {
            if (m_name->getString() == "Nova" && m_key->getString() == "NOVA-2091-STAR") {
                nova::loggedIn = true;
                this->onClose(nullptr);
                nova::openMenu();
            } else {
                Notification::create("Nombre o key incorrectos", NotificationIcon::Error)->show();
            }
        }

    public:
        static LoginPopup* create() {
            auto popup = new LoginPopup();
            if (popup->init()) {
                popup->autorelease();
                return popup;
            }
            delete popup;
            return nullptr;
        }
    };
}

void nova::openLogin() {
    LoginPopup::create()->show();
}
