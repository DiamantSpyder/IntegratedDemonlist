#include "../classes/IDPackLayer.hpp"
#include "../IntegratedDemonlist.hpp"
#include <Geode/binding/FLAlertLayer.hpp>
#include <Geode/binding/GJSearchObject.hpp>
#include <Geode/cocos/layers_scenes_transitions_nodes/CCTransition.h>
#include <Geode/modify/LevelBrowserLayer.hpp>
#include <Geode/ui/BasedButtonSprite.hpp>

using namespace geode::prelude;

class $modify(IDLevelBrowserLayer, LevelBrowserLayer) {
    bool init(GJSearchObject* object) {
        if (!LevelBrowserLayer::init(object)) return false;

        auto winSize = CCDirector::get()->getWinSize();

        // 1. Originaler Button (nur bei Map Packs)
        if (object->m_searchType == SearchType::MapPack) {
            auto demonlistButtonSprite = CircleButtonSprite::createWithSprite("ID_demonBtn_001.png"_spr);
            demonlistButtonSprite->getTopNode()->setScale(1.0f);
            auto demonlistButton = CCMenuItemSpriteExtra::create(
                demonlistButtonSprite,
                this,
                menu_selector(IDLevelBrowserLayer::onDemonlistPacks)
            );
            demonlistButton->setID("demonlist-button"_spr);
            auto y = demonlistButtonSprite->getContentHeight() / 2.0f + 4.0f;
            auto menu = CCMenu::create();
            menu->addChild(demonlistButton);
            menu->setPosition({ winSize.width - y, y });
            menu->setID("demonlist-menu"_spr);
            addChild(menu, 2);
        }

        // 2. Dein neuer LCL-Button (auf Search- / LevelBrowser-Seiten)
        if (object->m_searchType != SearchType::MapPack) {
            auto lclBtnSprite = CircleButtonSprite::createWithSpriteFrameName(
                "GJ_starBtn_001.png",
                1.0f,
                CircleBaseColor::Cyan,
                CircleBaseSize::Medium
            );

            auto lclButton = CCMenuItemSpriteExtra::create(
                lclBtnSprite,
                this,
                menu_selector(IDLevelBrowserLayer::onLCLButton)
            );
            lclButton->setID("lcl-browser-button"_spr);

            auto padding = lclBtnSprite->getContentHeight() / 2.0f + 4.0f;
            auto lclMenu = CCMenu::create();
            lclMenu->addChild(lclButton);
            lclMenu->setPosition({ winSize.width - padding, padding });
            lclMenu->setID("lcl-browser-menu"_spr);
            addChild(lclMenu, 2);
        }

        return true;
    }

    void onDemonlistPacks(CCObject* sender) {
        CCDirector::get()->pushScene(CCTransitionFade::create(0.5f, IDPackLayer::scene()));
    }

    void onLCLButton(CCObject* sender) {
        std::string levelIDs;
        for (size_t i = 0; i < IntegratedDemonlist::aredl.size(); ++i) {
            if (i > 0) levelIDs += ",";
            levelIDs += std::to_string(IntegratedDemonlist::aredl[i].id);
        }

        if (levelIDs.empty()) {
            FLAlertLayer::create("LCL", "Die LCL-Liste wird noch geladen oder ist leer.", "OK")->show();
            return;
        }

        auto searchObj = GJSearchObject::create(SearchType::Type19, levelIDs);
        CCDirector::get()->replaceScene(CCTransitionFade::create(0.5f, LevelBrowserLayer::scene(searchObj)));
    }
};
