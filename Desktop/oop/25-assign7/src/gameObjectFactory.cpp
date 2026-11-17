#include "gameObjectFactory.h"
#include "iconFactory.h"

std::unique_ptr<Player> SimpleGameObjectFactory::playerObject(Position pos) {
    return std::make_unique<Player>(IconFactory::NxMColor(Size(1, 1), RED), pos);
}

std::unique_ptr<Bomb> SimpleGameObjectFactory::bombObject(Position pos) {
    return std::make_unique<Bomb>(IconFactory::NxMColor(Size(1, 1), BLUE), pos);
}

std::unique_ptr<Star> SimpleGameObjectFactory::starObject(Position pos) {
    return std::make_unique<Star>(IconFactory::NxMColor(Size(1, 1), YELLOW), pos);
}

std::unique_ptr<Medicine> SimpleGameObjectFactory::medicineObject(Position pos) {
    return std::make_unique<Medicine>(IconFactory::NxMColor(Size(1, 1), GREEN), pos);
}
