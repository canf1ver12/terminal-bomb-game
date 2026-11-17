#ifndef GAMEOBJECTFACTORY_H
#define GAMEOBJECTFACTORY_H

#include "player.h"
#include "bomb.h"
#include "star.h"
#include "medicine.h"
#include "wall.h"
#include <memory>

struct SimpleGameObjectFactory {
    // index 0 是 P1，1 是 P2
    static std::unique_ptr<Player> playerObject(int index, Position pos);
    static std::unique_ptr<Bomb> bombObject(Position pos);
    static std::unique_ptr<Star> starObject(Position pos);
    static std::unique_ptr<Medicine> medicineObject(Position pos);
    static std::unique_ptr<Wall> wallObject(Position pos);
};

#endif
