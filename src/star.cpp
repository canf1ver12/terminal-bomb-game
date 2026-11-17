#include "star.h"

Star::Star(Icon icon, Position pos) : GameObject(icon, pos) {}

void Star::refreshStar(Position pos) {
    _pos = pos;
}
