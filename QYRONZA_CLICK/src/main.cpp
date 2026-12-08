#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/PlayerObject.hpp>

using namespace geode::prelude;

namespace {
    bool g_assistEnabled = true;
    uint64_t g_clickCount = 0;
    CCLabelBMFont* g_clickLabel = nullptr;
    CCLabelBMFont* g_assistLabel = nullptr;

    void refreshPanel() {
        if (g_clickLabel) {
            g_clickLabel->setString(fmt::format("CLICKS: {}", g_clickCount).c_str());
        }
        if (g_assistLabel) {
            g_assistLabel->setString(g_assistEnabled ? "ASSIST: ON" : "ASSIST: OFF");
        }
    }
}

class $modify(QYRONZAPlayLayer, PlayLayer) {
    struct Fields {
        CCMenu* panelMenu = nullptr;
    };

    bool init(GJGameLevel* level, bool dontCreateObjects) {
        if (!PlayLayer::init(level, dontCreateObjects)) return false;

        g_clickCount = 0;
        g_assistEnabled = Mod::get()->getSettingValue<bool>("no-death-assist");

        auto size = CCDirector::get()->getWinSize();

        // Fixed top-center counter, matching the requested three-line layout.
        auto topLine = CCLabelBMFont::create("_________________________", "chatFont.fnt");
        topLine->setScale(0.55f);
        topLine->setPosition({ size.width / 2.f, size.height - 8.f });
        topLine->setZOrder(10000);
        this->addChild(topLine, 10000);

        g_clickLabel = CCLabelBMFont::create("CLICKS: 0", "bigFont.fnt");
        g_clickLabel->setScale(0.55f);
        g_clickLabel->setPosition({ size.width / 2.f, size.height - 27.f });
        g_clickLabel->setZOrder(10000);
        this->addChild(g_clickLabel, 10000);

        auto bottomLine = CCLabelBMFont::create("_________________________", "chatFont.fnt");
        bottomLine->setScale(0.55f);
        bottomLine->setPosition({ size.width / 2.f, size.height - 46.f });
        bottomLine->setZOrder(10000);
        this->addChild(bottomLine, 10000);

        auto menu = CCMenu::create();
        menu->setPosition({ size.width / 2.f, size.height - 75.f });

        g_assistLabel = CCLabelBMFont::create("", "bigFont.fnt");
        g_assistLabel->setScale(0.42f);
        auto toggle = CCMenuItemSpriteExtra::create(
            g_assistLabel, this, menu_selector(QYRONZAPlayLayer::toggleAssist)
        );
        menu->addChild(toggle);
        menu->setZOrder(10000);
        this->addChild(menu, 10000);
        m_fields->panelMenu = menu;

        refreshPanel();
        return true;
    }

    void toggleAssist(CCObject*) {
        g_assistEnabled = !g_assistEnabled;
        refreshPanel();
    }

    void destroyPlayer(PlayerObject* player, GameObject* object) {
        if (g_assistEnabled) return;
        PlayLayer::destroyPlayer(player, object);
    }

    void onQuit() {
        g_clickLabel = nullptr;
        g_assistLabel = nullptr;
        g_clickCount = 0;
        PlayLayer::onQuit();
    }
};

// Count actual registered player-button presses.
class $modify(QYRONZAPlayerObject, PlayerObject) {
    bool pushButton(PlayerButton button) {
        bool result = PlayerObject::pushButton(button);
        ++g_clickCount;
        refreshPanel();
        return result;
    }
};

$on_mod(Loaded) {
    log::info("[QYRONZA CLICK] Top counter and in-game assist panel loaded.");
}
