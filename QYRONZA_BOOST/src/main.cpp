#include <Geode/Geode.hpp>
#include <Geode/modify/GameObject.hpp>

using namespace geode::prelude;

// Optional visual reduction. This skips GameObject shine effects only;
// it does not promise higher FPS or change other particle systems.
class $modify(QYRONZAGameObject, GameObject) {
    void playShineEffect() {
        if (Mod::get()->getSettingValue<bool>("disable-object-shine")) {
            return;
        }

        GameObject::playShineEffect();
    }
};

$on_mod(Loaded) {
    log::info("[QYRONZA BOOST] Visual settings loaded.");
}
