#include "../classes/IDPackLayer.hpp"
#include "../IntegratedDemonlist.hpp"
#include <Geode/binding/GJSearchObject.hpp>
#include <Geode/cocos/layers_scenes_transitions_nodes/CCTransition.h>
#include <Geode/modify/LevelBrowserLayer.hpp>
#include <Geode/ui/BasedButtonSprite.hpp>

using namespace geode::prelude;

std::vector<IDListDemon> IntegratedDemonlist::aredl;
std::vector<IDDemonPack> IntegratedDemonlist::aredlPacks;
std::vector<IDListDemon> IntegratedDemonlist::pemonlist;
bool IntegratedDemonlist::aredlLoaded = false;
bool IntegratedDemonlist::pemonlistLoaded = false;

void IntegratedDemonlist::loadAREDL(TaskHolder<web::WebResponse>& listener, Function<void()> success, CopyableFunction<void(int)> failure) {
    listener.spawn(
        web::WebRequest().get("https://gist.githubusercontent.com/DiamantSpyder/87c5d70573dd9a5a396bb6facc444b16/raw/f24a6a7af561fc93cb3bb425753c1da6c148b88e/levels_lcl_list"),
        [failure = std::move(failure), success = std::move(success)](web::WebResponse res) mutable {
            if (!res.ok()) return failure(res.code());

            aredlLoaded = true;
            aredl.clear();

            for (auto& level : jasmine::web::getArray(res)) {

                auto id = level.get<int>("level_id");
                if (!id.isOk()) continue;

                auto position = level.get<int>("position");
                if (!position.isOk()) continue;

                auto name = level.get<std::string>("name");
                if (!name.isOk()) continue;

                IDListDemon demon(id.unwrap(), position.unwrap(), std::move(name).unwrap());

                aredl.insert(std::ranges::upper_bound(aredl, demon, [](const IDListDemon& a, const IDListDemon& b) {
                    return a.position < b.position;
                }), std::move(demon));
            }

            success();
        }
    );
}

void IntegratedDemonlist::loadPemonlist(TaskHolder<web::WebResponse>& listener, Function<void()> success, CopyableFunction<void(int)> failure) {
    pemonlistLoaded = true;
    pemonlist.clear();
    success();
}

void IntegratedDemonlist::loadAREDLPacks(TaskHolder<web::WebResponse>& listener, Function<void()> success, CopyableFunction<void(int)> failure) {
    aredlPacks.clear();
    success();
}
