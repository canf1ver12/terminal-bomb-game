#include "player.h"
#include "environment.h"
#include <cmath>

Player::Player(Icon icon, Icon ghostIcon, Position pos)
    : GameObject(icon, pos), _dir(NONE), _isGhost(false), _ghostFramesLeft(0), _isAlive(true),
      _stars(0), _normalIcon(icon), _ghostIcon(ghostIcon){}

void Player::update(){
    _dir = NONE;
    // 如果是鬼魂更新鬼魂倒計時
    tick();
}

void Player::setDirection(Direction dir){
    _dir = dir;
}

Position Player::nextPosition() const{
    Position next = _pos;
    if (_dir == UP) {
        next.y()--;
    } else if (_dir == LEFT) {
        next.x()--;
    } else if (_dir == DOWN) {
        next.y()++;
    } else if (_dir == RIGHT) {
        next.x()++;
    }
    return next;
}

void Player::moveTo(Position pos){
    _pos = pos;
}

void Player::tick(){
    if(_isGhost && _isAlive){
        _ghostFramesLeft--;
        if(_ghostFramesLeft <= 0){
            _isAlive = false;
        }
    }
}

void Player::becomeGhost(){
    _isGhost = true;
    _icon = _ghostIcon;
    // GHOST_DURATION_SEC 秒內要吃到藥
    _ghostFramesLeft = secondsToFrames(GHOST_DURATION_SEC);
}

void Player::kill(){
    _isAlive = false;
}

void Player::recover(){
    _isGhost = false;
    _icon = _normalIcon;
    _ghostFramesLeft = 0;
}

bool Player::isDead() const{
    return !_isAlive;
}

bool Player::isInGhostForm() const{
    return _isGhost;
}

int Player::ghostSecondsLeft() const{
    return static_cast<int>(std::ceil(_ghostFramesLeft * SPF));
}

void Player::addStar(){
    ++_stars;
}

int Player::stars() const{
    return _stars;
}
