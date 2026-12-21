#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
using namespace geode::prelude;

class $modify(QBPlay, PlayLayer) {
    void onQBRestart(CCObject*)  { this->resetLevel(); }
    void onQBPause(CCObject*)    { this->pauseGame(false); }
    void onQBPractice(CCObject*) { this->togglePracticeMode(!m_isPracticeMode); }
    void onQBPlace(CCObject*)    { if (m_isPracticeMode) this->createCheckpoint(); }
    void onQBRemove(CCObject*)   { if (m_isPracticeMode) this->removeLastCheckpoint(); }

    bool init(GJGameLevel* level, bool useReplay, bool dontCreateObjects) {
        if (!PlayLayer::init(level, useReplay, dontCreateObjects)) return false;

        auto win = CCDirector::get()->getWinSize();
        float scale = (float)Mod::get()->getSettingValue<double>("scale");
        auto opacity = (GLubyte)(255 * Mod::get()->getSettingValue<double>("opacity"));

        auto menu = CCMenu::create();
        menu->setPosition({win.width - 30.f, win.height / 2});
        menu->setContentSize({50.f, 230.f});
        menu->setLayout(ColumnLayout::create()->setGap(6.f)->setAxisReverse(true));

        auto add = [&](const char* frame, SEL_MenuHandler h) {
            auto spr = CCSprite::createWithSpriteFrameName(frame);
            spr->setScale(scale);
            spr->setOpacity(opacity);
            menu->addChild(CCMenuItemSpriteExtra::create(spr, this, h));
        };
        add("GJ_replayBtn_001.png",   menu_selector(QBPlay::onQBRestart));
        add("GJ_pauseBtn_clean_001.png", menu_selector(QBPlay::onQBPause));
        add("GJ_practiceBtn_001.png", menu_selector(QBPlay::onQBPractice));
        add("GJ_checkBtn_001.png",    menu_selector(QBPlay::onQBPlace));
        add("GJ_deleteBtn_001.png",   menu_selector(QBPlay::onQBRemove));
        menu->updateLayout();

        m_uiLayer->addChild(menu, 100);
        return true;
    }
}; 
