#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/modify/LevelSelectLayer.hpp>
#include <Geode/modify/EditorUI.hpp>

using namespace geode::prelude;

// Helper: Builds the "PRO" badge with a cyan upper half and blue lower half
// positioned directly beneath the main "GEOMETRY DASH" title logo.
static CCNode* createProTitleBadge(CCNode* titleNode) {
    auto container = CCNode::create();
    container->setID("gd-pro-title-badge"_spr);

    auto topLabel = CCLabelBMFont::create("PRO", "bigFont.fnt");
    auto bottomLabel = CCLabelBMFont::create("PRO", "bigFont.fnt");
    if (!topLabel || !bottomLabel) {
        return container;
    }

    const float scale = 0.68f;
    topLabel->setScale(scale);
    bottomLabel->setScale(scale);

    // Upper half: bright cyan | Lower half: deep cobalt/blue
    topLabel->setColor({0, 235, 255});
    bottomLabel->setColor({18, 95, 255});

    auto size = topLabel->getScaledContentSize();
    container->setContentSize(size);
    container->setAnchorPoint({0.5f, 0.5f});

    // Clip topLabel to the upper half and bottomLabel to the lower half
    auto topClip = CCClippingNode::create();
    topClip->setContentSize(size);
    topClip->setAnchorPoint({0.5f, 0.5f});
    topClip->setPosition(size / 2.f);

    auto topStencil = CCDrawNode::create();
    CCPoint topPoly[4] = {
        {0.f, size.height * 0.48f},
        {size.width, size.height * 0.48f},
        {size.width, size.height + 4.f},
        {0.f, size.height + 4.f}
    };
    topStencil->drawPolygon(topPoly, 4, {1.f, 1.f, 1.f, 1.f}, 0.f, {0.f, 0.f, 0.f, 0.f});
    topClip->setStencil(topStencil);
    topLabel->setPosition(size / 2.f);
    topClip->addChild(topLabel);

    auto bottomClip = CCClippingNode::create();
    bottomClip->setContentSize(size);
    bottomClip->setAnchorPoint({0.5f, 0.5f});
    bottomClip->setPosition(size / 2.f);

    auto bottomStencil = CCDrawNode::create();
    CCPoint bottomPoly[4] = {
        {0.f, -4.f},
        {size.width, -4.f},
        {size.width, size.height * 0.52f},
        {0.f, size.height * 0.52f}
    };
    bottomStencil->drawPolygon(bottomPoly, 4, {1.f, 1.f, 1.f, 1.f}, 0.f, {0.f, 0.f, 0.f, 0.f});
    bottomClip->setStencil(bottomStencil);
    bottomLabel->setPosition(size / 2.f);
    bottomClip->addChild(bottomLabel);

    container->addChild(bottomClip, 1);
    container->addChild(topClip, 2);

    if (titleNode) {
        auto titlePos = titleNode->getPosition();
        auto titleSize = titleNode->getScaledContentSize();
        container->setPosition({
            titlePos.x,
            titlePos.y - (titleSize.height * 0.5f) - (size.height * 0.45f)
        });
    }

    return container;
}

// 1. Add cyan/blue "PRO" below "GEOMETRY DASH" on the title screen
class $modify(ProMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) {
            return false;
        }

        CCNode* mainTitle = this->getChildByID("main-title");
        if (!mainTitle) {
            // Fallback search if "main-title" ID isn't present on a custom layout
            for (auto* child : CCArrayExt<CCNode*>(this->getChildren())) {
                if (auto* spr = typeinfo_cast<CCSprite*>(child)) {
                    if (spr->getContentSize().width > 200.f && spr->getPositionY() > 180.f) {
                        mainTitle = spr;
                        break;
                    }
                }
            }
        }

        if (mainTitle) {
            auto badge = createProTitleBadge(mainTitle);
            this->addChild(badge, 10);
        }

        return true;
    }
};

// 2. Apply Stereo Madness-inspired vibrant cyan/blue/green styling to official main levels
class $modify(ProLevelSelectLayer, LevelSelectLayer) {
    bool init(int page) {
        if (!LevelSelectLayer::init(page)) {
            return false;
        }

        // Tint background toward deep electric blue reminiscent of Stereo Madness
        if (auto* bg = typeinfo_cast<CCSprite*>(this->getChildByID("background"))) {
            bg->setColor({10, 45, 220});
        }

        // Accentuate visible labels/bars with Stereo Madness cyan/green highlights
        for (auto* child : CCArrayExt<CCNode*>(this->getChildren())) {
            if (auto* lbl = typeinfo_cast<CCLabelBMFont*>(child)) {
                lbl->setColor({0, 245, 255});
            }
        }

        return true;
    }
};

// 3. Add extra Level Editor keybinds, including Ctrl + X for Copy & Paste
class $modify(ProEditorUI, EditorUI) {
    bool init(LevelEditorLayer* editorLayer) {
        if (!EditorUI::init(editorLayer)) {
            return false;
        }

        // Register this layer as a keyboard delegate so custom shortcuts trigger in the editor
        CCDirector::sharedDirector()->getKeyboardDispatcher()->addDelegate(this);
        return true;
    }

    void keyDown(enumKeyCodes key, double timestamp) {
        auto* kb = CCDirector::sharedDirector()->getKeyboardDispatcher();
        bool ctrl = kb->getControlKeyPressed();
        bool shift = kb->getShiftKeyPressed();

        // Ctrl + X: Copy selected objects and immediately Paste them
        if (ctrl && !shift && key == enumKeyCodes::KEY_X) {
            this->onCopy(nullptr);
            this->onPaste(nullptr);
            log::info("[Geometry Dash Pro] Executed Ctrl+X (Copy & Paste) in Editor");
            return;
        }

        // Ctrl + Shift + D: Quick Deselect All
        if (ctrl && shift && key == enumKeyCodes::KEY_D) {
            this->deselectAll();
            log::info("[Geometry Dash Pro] Executed Ctrl+Shift+D (Deselect All)");
            return;
        }

        EditorUI::keyDown(key, timestamp);
    }
};
