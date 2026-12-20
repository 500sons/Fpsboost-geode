#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/ui/GeodeUI.hpp>
#include <Geode/cocos/draw_nodes/CCDrawNode.h>

#include <cstdio>

using namespace geode::prelude;

namespace {
    constexpr float kHudCircleRadius = 27.f;
    constexpr float kHudButtonOffsetX = 38.f;
    constexpr float kHudButtonOffsetY = 58.f;

    bool g_performanceModeWasSet = false;
    bool g_previousPerformanceMode = false;

    void enableLowDetailMode() {
        auto* gameManager = GameManager::get();
        if (!gameManager) {
            return;
        }

        if (!g_performanceModeWasSet) {
            g_previousPerformanceMode = gameManager->m_performanceMode;
            g_performanceModeWasSet = true;
        }
        gameManager->m_performanceMode = true;
    }

    void restoreLowDetailMode() {
        if (!g_performanceModeWasSet) {
            return;
        }

        if (auto* gameManager = GameManager::get()) {
            gameManager->m_performanceMode = g_previousPerformanceMode;
        }
        g_performanceModeWasSet = false;
    }

    class FpsHud final : public CCNode {
    public:
        static FpsHud* create() {
            auto* node = new FpsHud();
            if (node && node->init()) {
                node->autorelease();
                return node;
            }
            CC_SAFE_DELETE(node);
            return nullptr;
        }

        bool init() {
            if (!CCNode::init()) {
                return false;
            }

            auto* circle = CCDrawNode::create();
            if (!circle) {
                return false;
            }
            circle->setContentSize({kHudCircleRadius * 2.f, kHudCircleRadius * 2.f});
            circle->drawDot(
                {kHudCircleRadius, kHudCircleRadius},
                kHudCircleRadius,
                {0.13f, 0.37f, 0.78f, 0.97f}
            );

            m_fpsTitle = CCLabelBMFont::create("FPS", "bigFont.fnt");
            m_fpsValue = CCLabelBMFont::create("--", "bigFont.fnt");
            if (!m_fpsTitle || !m_fpsValue) {
                return false;
            }

            // Material-inspired blue surface with a crisp two-line readout.
            m_fpsTitle->setScale(0.34f);
            m_fpsTitle->setPosition({kHudCircleRadius, 34.f});
            m_fpsValue->setScale(0.40f);
            m_fpsValue->setPosition({kHudCircleRadius, 18.f});
            m_fpsTitle->setColor({255, 255, 255});
            m_fpsValue->setColor({255, 255, 255});
            circle->addChild(m_fpsTitle);
            circle->addChild(m_fpsValue);

            auto* button = CCMenuItemSpriteExtra::create(
                circle,
                this,
                menu_selector(FpsHud::onPressed)
            );
            if (!button) {
                return false;
            }

            auto* menu = CCMenu::create();
            if (!menu) {
                return false;
            }
            menu->addChild(button);
            menu->setPosition({
                CCDirector::sharedDirector()->getWinSize().width - kHudButtonOffsetX,
                CCDirector::sharedDirector()->getWinSize().height - kHudButtonOffsetY
            });
            this->addChild(menu);

            this->scheduleUpdate();
            return true;
        }

        void update(float dt) override {
            CCNode::update(dt);

            if (!Mod::get()->getSettingValue<bool>("show-hud")) {
                this->setVisible(false);
                return;
            }
            this->setVisible(true);

            ++m_frameCount;
            m_elapsed += dt;
            if (m_elapsed >= 0.5f) {
                auto const fps = static_cast<unsigned int>(m_frameCount / m_elapsed + 0.5f);
                char text[8];
                std::snprintf(text, sizeof(text), "%u", fps);
                m_fpsValue->setString(text);
                m_frameCount = 0;
                m_elapsed = 0.f;
            }
        }

    private:
        void onPressed(CCObject*) {
            // Opens Geode's settings popup, which follows the player's selected
            // theme and exposes the live performance toggles.
            geode::openSettingsPopup(Mod::get());
        }

        CCLabelBMFont* m_fpsTitle = nullptr;
        CCLabelBMFont* m_fpsValue = nullptr;
        unsigned int m_frameCount = 0;
        float m_elapsed = 0.f;
    };
}

class $modify(FpsBoosterPlayLayer, PlayLayer) {
    bool init(GJGameLevel* level, bool dontCreateObjects) {
        if (Mod::get()->getSettingValue<bool>("low-detail-mode")) {
            // GD's native performance mode skips objects that provide an LDM
            // variant; save and restore the player's previous global setting.
            enableLowDetailMode();
        }
        else {
            restoreLowDetailMode();
        }

        if (!PlayLayer::init(level, dontCreateObjects)) {
            restoreLowDetailMode();
            return false;
        }

        // Keep the lightweight node alive even when hidden so the toggle can
        // be changed without restarting the level.
        if (auto* hud = FpsHud::create()) {
            this->addChild(hud, 10000);
        }
        return true;
    }

    void onQuit() {
        PlayLayer::onQuit();
        restoreLowDetailMode();
    }
};
