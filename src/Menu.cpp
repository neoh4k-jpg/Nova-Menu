#include "Nova.hpp"
#include <Geode/ui/Popup.hpp>
#include <algorithm>
#include <string>
#include <vector>

using namespace geode::prelude;

namespace {
    struct Option { int tab; char const* key; char const* name; };

    constexpr char const* TABS[] = { "Global", "Level", "Bypass", "Player", "Labels" };

    constexpr Option OPTIONS[] = {
        { 1, "autopractice", "Auto Practice Mode" },
        { 2, "icons", "Unlock Icons" },
        { 2, "colors", "Unlock Colors" },
        { 3, "noclip", "Noclip" },
        { 3, "jumphack", "Jump Hack" },
        { 3, "nodeath", "No Death Effect" },
        { 3, "hideplayer", "Hide Player" },
        { 3, "nowave", "No Wave Trail" },
        { 4, "fps", "FPS" },
        { 4, "percent", "Porcentaje" },
        { 4, "attempts", "Intentos" },
    };

    class NovaPopup : public Popup {
        int m_tab = 0;
        std::vector<CCNode*> m_items;
        std::vector<ButtonSprite*> m_tabSprites;
        CCLabelBMFont* m_speedLabel = nullptr;

        bool init() override {
            if (!Popup::init(400.f, 250.f)) return false;

            auto background = CCLayerColor::create({ 30, 34, 54, 255 }, 400.f, 250.f);
            m_mainLayer->addChild(background, -1);

            for (int i = 0; i < 5; i++) {
                auto sprite = ButtonSprite::create(TABS[i], 80, true, "bigFont.fnt", "GJ_button_04.png", 30.f, 0.6f);
                auto button = CCMenuItemExt::createSpriteExtra(sprite, [this, i](auto) {
                    this->showTab(i);
                });
                m_tabSprites.push_back(sprite);
                m_buttonMenu->addChildAtPosition(button, Anchor::Left, { 58.f, 80.f - i * 40.f });
            }

            this->showTab(0);
            return true;
        }

        void addText(char const* text, float x, float y, float scale) {
            auto label = CCLabelBMFont::create(text, "bigFont.fnt");
            label->setScale(scale);
            label->setAnchorPoint({ 0.f, 0.5f });
            m_mainLayer->addChildAtPosition(label, Anchor::Left, { x, y });
            m_items.push_back(label);
        }

        void addButton(char const* text, float x, float y, float change) {
            auto button = CCMenuItemExt::createSpriteExtra(ButtonSprite::create(text), [this, change](auto) {
                float value = std::clamp(nova::speed() + change, 0.25f, 3.f);
                Mod::get()->setSavedValue("speed", static_cast<double>(value));
                this->updateSpeed();
            });
            m_buttonMenu->addChildAtPosition(button, Anchor::Left, { x, y });
            m_items.push_back(button);
        }

        void updateSpeed() {
            m_speedLabel->setString(fmt::format("{:.2f}x", nova::speed()).c_str());
        }

        void showTab(int tab) {
            m_tab = tab;
            for (auto item : m_items) item->removeFromParent();
            m_items.clear();
            m_speedLabel = nullptr;

            for (int i = 0; i < 5; i++) {
                m_tabSprites[i]->setColor(i == tab ? ccColor3B { 140, 200, 255 } : ccColor3B { 255, 255, 255 });
            }

            float y = 80.f;
            for (auto const& option : OPTIONS) {
                if (option.tab != tab) continue;
                char const* key = option.key;
                auto toggle = CCMenuItemExt::createTogglerWithStandardSprites(0.7f, [key](auto sender) {
                    // isToggled() todavia tiene el estado anterior al toque
                    Mod::get()->setSavedValue(key, !sender->isToggled());
                });
                toggle->toggle(Mod::get()->getSavedValue<bool>(key, false));
                m_buttonMenu->addChildAtPosition(toggle, Anchor::Left, { 140.f, y });
                m_items.push_back(toggle);
                this->addText(option.name, 160.f, y, 0.5f);
                y -= 36.f;
            }

            if (tab == 0) {
                this->addText("Speedhack", 130.f, 80.f, 0.5f);
                this->addButton("-", 160.f, 40.f, -0.25f);
                this->addText("", 210.f, 40.f, 0.6f);
                m_speedLabel = static_cast<CCLabelBMFont*>(m_items.back());
                this->addButton("+", 310.f, 40.f, 0.25f);
                this->updateSpeed();
                this->addText("Safe Mode: siempre activo", 130.f, -20.f, 0.4f);
            }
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
