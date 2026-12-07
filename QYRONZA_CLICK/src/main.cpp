#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/PlayerObject.hpp>

using namespace geode::prelude;

// QYRONZA CLICK: optional no-death assist. When enabled, the game does not
// process player death through PlayLayer::destroyPlayer. It does not move
// the player or solve level layouts automatically.
class $modify(QYRONZAPlayLayer, PlayLayer) {
    void destroyPlayer(PlayerObject* player, GameObject* object) {
        if (Mod::get()->getSettingValue<bool>("no-death-assist")) {
            return;
        }
        PlayLayer::destroyPlayer(player, object);
    }
};

// Counts actual input presses so the player can see that taps are registered.
class $modify(QYRONZAPlayerObject, PlayerObject) {
    struct Fields {
        uint64_t presses = 0;
        CCLabelBMFont* counter = nullptr;
    };

    void pushButton(PlayerButton button) {
        PlayerObject::pushButton(button);
        ++m_fields->presses;

        if (!m_fields->counter) {
            auto label = CCLabelBMFont::create("CLICK 0", "bigFont.fnt");
            if (!label) return;
            label->setScale(0.35f);
            label->setPosition(ccp(0.f, 58.f));
            label->setID("qyronza-click-counter");
            this->addChild(label, 100);
            m_fields->counter = label;
        }

        m_fields->counter->setString(
            fmt::format("CLICK {}", m_fields->presses).c_str()
        );
    }
};

$on_mod(Loaded) {
    log::info("[QYRONZA CLICK] Input counter and optional no-death assist loaded.");
}
