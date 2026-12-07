#include <Geode/Geode.hpp>
#include <Geode/modify/PlayerObject.hpp>

using namespace geode::prelude;

// Counts input presses per player and displays the count above that player.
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
            if (!label) {
                log::warn("[QYRONZA CLICK] Could not create the counter label.");
                return;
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
    }
};

$on_mod(Loaded) {
    log::info("[QYRONZA CLICK] Press counter loaded.");
}
