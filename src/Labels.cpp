#include "Nova.hpp"
#include <Geode/modify/PlayLayer.hpp>
#include <string>

using namespace geode::prelude;

class $modify(NovaLabelLayer, PlayLayer) {
    struct Fields {
        CCLabelBMFont* label = nullptr;
    };

    void postUpdate(float dt) {
        PlayLayer::postUpdate(dt);

        if (!m_fields->label) {
            auto label = CCLabelBMFont::create("", "chatFont.fnt");
            label->setAnchorPoint({ 0.f, 0.f });
            label->setPosition({ 6.f, 6.f });
            label->setScale(0.7f);
            this->m_uiLayer->addChild(label, 100);
            m_fields->label = label;
        }

        std::string text;
        float delta = CCDirector::get()->getDeltaTime();
        if (nova::on("fps") && delta > 0.f) text += fmt::format("FPS: {:.0f}\n", 1.f / delta);
        if (nova::on("percent")) text += fmt::format("{:.2f}%\n", this->getCurrentPercent());
        if (nova::on("attempts")) text += fmt::format("Intento {}\n", m_attempts);
        m_fields->label->setString(text.c_str());
    }
};
