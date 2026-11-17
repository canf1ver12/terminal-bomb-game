#include "medicine.h"
#include "iconFactory.h"
#include "environment.h"

Medicine::Medicine(Icon icon, Position pos)
    : TimeObject(icon, pos), _flashColors{GREEN, CYAN} {
}

void Medicine::update() {
    TimeObject::update();
    // 每 0.5 秒換一次顏色
    const int cycle = secondsToFrames(0.5);
    if (_elapsedFrames % cycle == 0) {
        Color c = _flashColors[(_elapsedFrames / cycle) % _flashColors.size()];
        _icon = IconFactory::NxMColor(Size(1, 1), c);
    }
}

bool Medicine::isExpired() const {
    return TimeObject::isExpired(MEDICINE_LIFETIME_SEC);
}
