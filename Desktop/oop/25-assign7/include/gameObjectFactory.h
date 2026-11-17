#ifndef GAMEOBJECTFACTORY_H
#define GAMEOBJECTFACTORY_H

#include "player.h"
#include "bomb.h"
#include "star.h"
#include "medicine.h"
#include <memory>

struct SimpleGameObjectFactory {
    static std::unique_ptr<Player> playerObject(Position pos);
    static std::unique_ptr<Bomb> bombObject(Position pos);
    static std::unique_ptr<Star> starObject(Position pos);
    static std::unique_ptr<Medicine> medicineObject(Position pos);
};

#endif
