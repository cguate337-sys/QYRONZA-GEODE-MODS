#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/PlayerObject.hpp>

using namespace geode::prelude;

// QYRONZA CLICK: optional no-death assistance.
// When enabled, collisions do not end the run. This does not steer the
// character or solve the level automatically.
class $modify(QYRONZAPlayLayer, PlayLayer) {
    void destroyPlayer(PlayerObject* player, GameObject* object) {
        if (Mod::get()->getSettingValue<bool>("no-death-assist")) {
            return;
        }
        PlayLayer::destroyPlayer(player, object);
    }
};

// Shows registered presses. Keep the original game's bool return value.
class $modify(QYRONZAPlayerObject, PlayerObject) {
    struct Fields {
        uint64_t presses = 0;
        CCLabelBMFont* counter = nullptr;
    };

    bool pushButton(PlayerButton button) {
        bool result = PlayerObject::pushButton(button);
        ++m_fields->presses;

        if (!m_fields->counter) {
            auto label = CCLabelBMFont::create("CLICK 0", "bigFont.fnt");
            if (!label) {
                log::warn("[QYRONZA CLICK] Could not create the counter label.");
                return result;
            }

            label->setScale(0.35f);
            label->setPosition(ccp(0.f, 58.f));
            label->setID("qyronza-click-counter");
            this->addChild(label, 100);
            m_fields->counter = label;
        }

        m_fields->counter->setString(
            fmt::format("CLICK {}", m_fields->presses).c_str()
        );
        return result;
    }
};

$on_mod(Loaded) {
    log::info("[QYRONZA CLICK] Press counter and optional no-death assistance loaded.");
}
