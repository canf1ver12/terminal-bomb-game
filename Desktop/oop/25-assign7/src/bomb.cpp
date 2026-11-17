#include "bomb.h"
#include "environment.h"

Bomb::Bomb(Icon icon, Position pos) : TimeObject(icon, pos) {
}

bool Bomb::isExpired() const{
    return TimeObject::isExpired(BOMB_LIFETIME_SEC);
}

void Bomb::refresh(Position pos) {
    _pos = pos;
    resetTimer();
}
