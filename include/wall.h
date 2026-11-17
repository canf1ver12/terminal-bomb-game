#ifndef WALL_H
#define WALL_H

#include "gameObject.h"

// 不能穿越的圍牆
class Wall : public GameObject {
public:
    Wall(Icon icon, Position pos) : GameObject(icon, pos) {}
};

#endif
