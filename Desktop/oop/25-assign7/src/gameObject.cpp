#include "gameObject.h"
#include "environment.h"

GameObject::GameObject(Icon icon, Position pos) : _pos(pos), _icon(icon) {
}
GameObject::~GameObject() {}

void GameObject::update() {
}

