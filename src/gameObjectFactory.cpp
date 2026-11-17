#include "gameObjectFactory.h"
#include "iconFactory.h"

namespace {

Icon emoji(const std::string& str) {
    return IconFactory::NxMColor(Size(1, 1), NOCHANGE, str);
}

} // namespace

std::unique_ptr<Player> SimpleGameObjectFactory::playerObject(int index, Position pos) {
    if (index == 0) {
        return std::make_unique<Player>(emoji("😋"), emoji("👻"), pos);
    }
    return std::make_unique<Player>(emoji("😎"), emoji("👽"), pos);
}

std::unique_ptr<Bomb> SimpleGameObjectFactory::bombObject(Position pos) {
    return std::make_unique<Bomb>(emoji("💣"), pos);
}

std::unique_ptr<Star> SimpleGameObjectFactory::starObject(Position pos) {
    return std::make_unique<Star>(emoji("⭐"), pos);
}

std::unique_ptr<Medicine> SimpleGameObjectFactory::medicineObject(Position pos) {
    return std::make_unique<Medicine>(emoji("💊"), pos);
}

std::unique_ptr<Wall> SimpleGameObjectFactory::wallObject(Position pos) {
    return std::make_unique<Wall>(emoji("🧱"), pos);
}
