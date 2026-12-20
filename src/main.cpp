#include <Geode/Geode.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include <Geode/modify/GameObject.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/ui/GeodeUI.hpp>
#include <Geode/cocos/draw_nodes/CCDrawNode.h>

#include <algorithm>
#include <cmath>
#include <cstdio>

using namespace geode::prelude;

namespace {
    constexpr float kHudRadius = 37.f;
    constexpr float kHudDiameter = kHudRadius * 2.f;
    constexpr float kHudButtonMargin = 12.f;

    bool g_performanceModeWasSet = false;
    bool g_previousPerformanceMode = false;
    bool g_ultraGraphicsActive = false;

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

    CCDrawNode* makeDot(CCPoint const& position, float radius, ccColor4F const& color) {
        auto* dot = CCDrawNode::create();
        if (!dot) {
            return nullptr;
        }
        dot->setContentSize({kHudDiameter, kHudDiameter});
        dot->drawDot(position, radius, color);
        return dot;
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

            auto* face = CCNode::create();
            if (!face) {
                return false;
            }
            face->setContentSize({kHudDiameter, kHudDiameter});

            // A layered, elevated Material-inspired surface: soft shadow, dark
            // edge, and a bright blue face. All decoration is drawn in Cocos.
            auto* shadow = makeDot({kHudRadius, kHudRadius - 2.f}, 36.f, {0.f, 0.f, 0.f, 0.30f});
            auto* rim = makeDot({kHudRadius, kHudRadius}, 35.f, {0.08f, 0.16f, 0.35f, 1.f});
            auto* surface = makeDot({kHudRadius, kHudRadius}, 32.f, {0.24f, 0.37f, 0.96f, 1.f});
            if (!shadow || !rim || !surface) {
                return false;
            }
            face->addChild(shadow);
            face->addChild(rim);
            face->addChild(surface);

            // Small traffic-light indicator communicates current performance.
            m_statusGreen = makeDot({61.f, 60.f}, 4.2f, {0.45f, 0.90f, 0.68f, 1.f});
            m_statusAmber = makeDot({61.f, 60.f}, 4.2f, {1.f, 0.76f, 0.34f, 1.f});
            m_statusRed = makeDot({61.f, 60.f}, 4.2f, {1.f, 0.42f, 0.42f, 1.f});
            if (!m_statusGreen || !m_statusAmber || !m_statusRed) {
                return false;
            }
            face->addChild(m_statusGreen);
            face->addChild(m_statusAmber);
            face->addChild(m_statusRed);
            m_statusGreen->setVisible(false);
            m_statusAmber->setVisible(false);
            m_statusRed->setVisible(false);

            m_fpsTitle = CCLabelBMFont::create("FPS", "bigFont.fnt");
            m_fpsValue = CCLabelBMFont::create("--", "bigFont.fnt");
            m_frameTime = CCLabelBMFont::create("-- ms", "bigFont.fnt");
            m_peakValue = CCLabelBMFont::create("MAX --", "bigFont.fnt");
            if (!m_fpsTitle || !m_fpsValue || !m_frameTime || !m_peakValue) {
                return false;
            }

            m_fpsTitle->setScale(0.30f);
            m_fpsTitle->setPosition({kHudRadius, 55.f});
            m_fpsValue->setScale(0.52f);
            m_fpsValue->setPosition({kHudRadius, 40.f});
            m_frameTime->setScale(0.27f);
            m_frameTime->setPosition({kHudRadius, 25.f});
            m_peakValue->setScale(0.23f);
            m_peakValue->setPosition({kHudRadius, 12.f});

            m_fpsTitle->setColor({255, 255, 255});
            m_fpsValue->setColor({255, 255, 255});
            m_frameTime->setColor({232, 237, 255});
            m_peakValue->setColor({208, 219, 255});
            face->addChild(m_fpsTitle);
            face->addChild(m_fpsValue);
            face->addChild(m_frameTime);
            face->addChild(m_peakValue);

            auto* button = CCMenuItemSpriteExtra::create(
                face,
                this,
                menu_selector(FpsHud::onPressed)
            );
            if (!button) {
                return false;
            }

            m_menu = CCMenu::create();
            if (!m_menu) {
                return false;
            }
            m_menu->addChild(button);
            this->addChild(m_menu);
            this->refreshButtonLayout(true);
            this->scheduleUpdate();
            return true;
        }

        void update(float dt) override {
            CCNode::update(dt);

            if (!Mod::get()->getSettingValue<bool>("show-hud")) {
                this->setVisible(false);
                m_frameCount = 0;
                m_elapsed = 0.f;
                return;
            }
            this->setVisible(true);
            this->refreshButtonLayout(false);

            auto const showFrameTime = Mod::get()->getSettingValue<bool>("show-frame-time");
            auto const showPeak = Mod::get()->getSettingValue<bool>("show-peak-fps");
            m_frameTime->setVisible(showFrameTime);
            m_peakValue->setVisible(showPeak);

            m_frameCount++;
            m_elapsed += dt;
            auto const sampleInterval = Mod::get()->getSettingValue<float>("fps-update-interval");
            if (m_elapsed < sampleInterval || m_frameCount == 0) {
                return;
            }

            auto const measuredFps = static_cast<float>(m_frameCount) / m_elapsed;
            auto const fps = static_cast<unsigned int>(measuredFps + 0.5f);
            m_peakFps = std::max(m_peakFps, fps);

            char text[24];
            std::snprintf(text, sizeof(text), "%u", fps);
            m_fpsValue->setString(text);

            std::snprintf(text, sizeof(text), "%.1f ms", 1000.f / measuredFps);
            m_frameTime->setString(text);

            std::snprintf(text, sizeof(text), "MAX %u", m_peakFps);
            m_peakValue->setString(text);

            m_statusGreen->setVisible(fps >= 55);
            m_statusAmber->setVisible(fps >= 30 && fps < 55);
            m_statusRed->setVisible(fps < 30);

            m_frameCount = 0;
            m_elapsed = 0.f;
        }

    private:
        void refreshButtonLayout(bool force) {
            auto const scale = Mod::get()->getSettingValue<float>("hud-size");
            auto const windowSize = CCDirector::sharedDirector()->getWinSize();
            if (!force && std::fabs(scale - m_appliedScale) < 0.001f &&
                windowSize.width == m_lastWindowSize.width &&
                windowSize.height == m_lastWindowSize.height) {
                return;
            }

            m_appliedScale = scale;
            m_lastWindowSize = windowSize;
            m_menu->setScale(scale);
            auto const inset = kHudRadius * scale + kHudButtonMargin;
            m_menu->setPosition({windowSize.width - inset, windowSize.height - inset});
        }

        void onPressed(CCObject*) {
            geode::openSettingsPopup(Mod::get());
        }

        CCMenu* m_menu = nullptr;
        CCLabelBMFont* m_fpsTitle = nullptr;
        CCLabelBMFont* m_fpsValue = nullptr;
        CCLabelBMFont* m_frameTime = nullptr;
        CCLabelBMFont* m_peakValue = nullptr;
        CCDrawNode* m_statusGreen = nullptr;
        CCDrawNode* m_statusAmber = nullptr;
        CCDrawNode* m_statusRed = nullptr;
        unsigned int m_frameCount = 0;
        unsigned int m_peakFps = 0;
        float m_elapsed = 0.f;
        float m_appliedScale = -1.f;
        CCSize m_lastWindowSize = CCSizeZero;
    };
}

// Keep decoration objects hidden even if a visibility/group update tries to
// reveal them later in the level.
class $modify(FpsBoosterGameObject, GameObject) {
    void setVisible(bool visible) {
        if (g_ultraGraphicsActive && this->m_isDecoration) {
            visible = false;
        }
        GameObject::setVisible(visible);
    }
};

// In Ultra Low Graphics mode, hide objects explicitly marked as decoration.
// They remain in the level's object/collision data; only their rendering is
// suppressed, so gameplay objects and triggers are not removed.
class $modify(FpsBoosterGameLayer, GJBaseGameLayer) {
    void addObject(GameObject* object) {
        GJBaseGameLayer::addObject(object);
        if (g_ultraGraphicsActive && object && object->m_isDecoration) {
            object->setVisible(false);
        }
    }
};

class $modify(FpsBoosterPlayLayer, PlayLayer) {
    bool init(GJGameLevel* level, bool dontCreateObjects) {
        auto const lowDetailEnabled = Mod::get()->getSettingValue<bool>("low-detail-mode");
        g_ultraGraphicsActive = Mod::get()->getSettingValue<bool>("ultra-low-graphics");

        if (lowDetailEnabled || g_ultraGraphicsActive) {
            // GD's native performance mode skips objects that provide an LDM
            // variant; save and restore the player's previous global setting.
            enableLowDetailMode();
        }
        else {
            restoreLowDetailMode();
        }

        if (!PlayLayer::init(level, dontCreateObjects)) {
            g_ultraGraphicsActive = false;
            restoreLowDetailMode();
            return false;
        }

        if (g_ultraGraphicsActive) {
            // Also stop expensive non-gameplay scene visuals. These affect the
            // current level only and are discarded with its PlayLayer.
            this->toggleBGEffectVisibility(false);
            this->toggleMGVisibility(false);
            this->toggleGlitter(false);
        }

        if (auto* hud = FpsHud::create()) {
            this->addChild(hud, 10000);
        }
        return true;
    }

    void onQuit() {
        PlayLayer::onQuit();
        g_ultraGraphicsActive = false;
        restoreLowDetailMode();
    }
};
