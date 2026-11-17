#include "timeObject.h"
#include "environment.h"

TimeObject::TimeObject(Icon icon, Position pos)
    : GameObject(icon, pos), _elapsedFrames(0) {
}

void TimeObject::update() {
    ++_elapsedFrames;
}

void TimeObject::resetTimer() {
    _elapsedFrames = 0;
}

bool TimeObject::isExpired(double limitSec) const {
    return _elapsedFrames >= secondsToFrames(limitSec);
}
