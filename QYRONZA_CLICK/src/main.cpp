#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>

using namespace geode::prelude;

namespace {
    bool g_assistEnabled = true;
    uint64_t g_clickCount = 0;
    class QYRONZAFloatPanel;
    QYRONZAFloatPanel* g_panel = nullptr;
    CCLabelBMFont* g_topCounter = nullptr;

    void refreshPanel();
}

class QYRONZAFloatPanel : public CCLayer {
protected:
    CCLabelBMFont* m_status = nullptr;
    CCLabelBMFont* m_count = nullptr;
    CCPoint m_dragOffset = CCPointZero;
    bool m_moved = false;

public:
    static QYRONZAFloatPanel* create() {
        auto ret = new QYRONZAFloatPanel();
        if (ret && ret->init()) {
            ret->autorelease();
            return ret;
        }
        CC_SAFE_DELETE(ret);
        return nullptr;
    }

    bool init() {
        if (!CCLayer::init()) return false;

        this->setContentSize({210.f, 88.f});

        auto bg = CCLayerColor::create(ccc4(9, 15, 31, 225), 210.f, 88.f);
        this->addChild(bg);

        auto edge = CCLayerColor::create(ccc4(0, 190, 255, 255), 210.f, 2.f);
        edge->setPosition({0.f, 86.f});
        this->addChild(edge);

        auto title = CCLabelBMFont::create("QYRONZA CLICK", "bigFont.fnt");
        title->setScale(0.48f);
        title->setAnchorPoint({0.f, 0.5f});
        title->setPosition({10.f, 69.f});
        this->addChild(title);

        m_count = CCLabelBMFont::create("CLICKS: 0", "chatFont.fnt");
        m_count->setScale(0.72f);
        m_count->setAnchorPoint({0.f, 0.5f});
        m_count->setPosition({10.f, 48.f});
        this->addChild(m_count);

        m_status = CCLabelBMFont::create("ASSIST: ON  [TAP]", "chatFont.fnt");
        m_status->setScale(0.72f);
        m_status->setAnchorPoint({0.f, 0.5f});
        m_status->setPosition({10.f, 23.f});
        this->addChild(m_status);

        auto hint = CCLabelBMFont::create("DRAG TO MOVE", "chatFont.fnt");
        hint->setScale(0.42f);
        hint->setAnchorPoint({1.f, 0.5f});
        hint->setPosition({200.f, 8.f});
        this->addChild(hint);

        this->setTouchEnabled(true);
        this->setTouchMode(kCCTouchesOneByOne);
        return true;
    }

    bool ccTouchBegan(CCTouch* touch, CCEvent*) {
        auto local = this->convertToNodeSpace(touch->getLocation());
        if (!CCRect(0.f, 0.f, 210.f, 88.f).containsPoint(local)) return false;
        m_dragOffset = touch->getLocation() - this->getPosition();
        m_moved = false;
        return true;
    }

    void ccTouchMoved(CCTouch* touch, CCEvent*) {
        auto target = touch->getLocation() - m_dragOffset;
        auto old = this->getPosition();
        if (ccpDistance(old, target) > 5.f) m_moved = true;

        auto parent = this->getParent();
        if (parent) {
            auto size = CCDirector::get()->getWinSize();
            target.x = clampf(target.x, 105.f, size.width - 105.f);
            target.y = clampf(target.y, 44.f, size.height - 44.f);
            this->setPosition(target);
        }
    }

    void ccTouchEnded(CCTouch* touch, CCEvent*) {
        auto local = this->convertToNodeSpace(touch->getLocation());
        if (!m_moved && CCRect(5.f, 8.f, 200.f, 25.f).containsPoint(local)) {
            g_assistEnabled = !g_assistEnabled;
            refreshPanel();
        }
    }

    void refresh() {
        if (m_count) {
            m_count->setString(fmt::format("CLICKS: {}", g_clickCount).c_str());
        }
        if (m_status) {
            m_status->setString(g_assistEnabled ? "ASSIST: ON  [TAP]" : "ASSIST: OFF [TAP]");
        }
    }
};

namespace {
    void refreshPanel() {
        if (g_topCounter) {
            g_topCounter->setString(fmt::format("CLICKS: {}", g_clickCount).c_str());
        }
        if (g_panel) g_panel->refresh();
    }
}

class $modify(QYRONZAPlayLayer, PlayLayer) {
    bool init(GJGameLevel* level, bool dontCreateObjects) {
        if (!PlayLayer::init(level, dontCreateObjects)) return false;

        g_clickCount = 0;
        g_assistEnabled = Mod::get()->getSettingValue<bool>("no-death-assist");

        auto size = CCDirector::get()->getWinSize();

        auto topLine = CCLabelBMFont::create("_________________________", "chatFont.fnt");
        topLine->setScale(0.55f);
        topLine->setPosition({size.width / 2.f, size.height - 8.f});
        this->addChild(topLine, 10000);

        g_topCounter = CCLabelBMFont::create("CLICKS: 0", "bigFont.fnt");
        g_topCounter->setScale(0.55f);
        g_topCounter->setPosition({size.width / 2.f, size.height - 27.f});
        this->addChild(g_topCounter, 10000);

        auto bottomLine = CCLabelBMFont::create("_________________________", "chatFont.fnt");
        bottomLine->setScale(0.55f);
        bottomLine->setPosition({size.width / 2.f, size.height - 46.f});
        this->addChild(bottomLine, 10000);

        g_panel = QYRONZAFloatPanel::create();
        if (g_panel) {
            g_panel->setPosition({size.width - 118.f, size.height - 112.f});
            this->addChild(g_panel, 10001);
        }

        refreshPanel();
        return true;
    }

    void destroyPlayer(PlayerObject* player, GameObject* object) {
        if (g_assistEnabled) return;
        PlayLayer::destroyPlayer(player, object);
    }

    void onQuit() {
        g_panel = nullptr;
        g_topCounter = nullptr;
        g_clickCount = 0;
        PlayLayer::onQuit();
    }
};

// Count only actual player-1 jump press events, not internal PlayerObject calls.
class $modify(QYRONZABaseLayer, GJBaseGameLayer) {
    void handleButton(bool down, int button, bool isPlayer1) {
        GJBaseGameLayer::handleButton(down, button, isPlayer1);
        if (down && button == 1 && isPlayer1 && PlayLayer::get()) {
            ++g_clickCount;
            refreshPanel();
        }
    }
};

$on_mod(Loaded) {
    log::info("[QYRONZA CLICK] Floating draggable panel and press counter loaded.");
}
