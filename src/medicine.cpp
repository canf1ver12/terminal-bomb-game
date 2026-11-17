#include "medicine.h"
#include "environment.h"

Medicine::Medicine(Icon icon, Position pos)
    : TimeObject(icon, pos), _flashColors{GREEN, NOCHANGE} {
}

void Medicine::update() {
    TimeObject::update();
    // 每 0.5 秒換一次顏色
    const int cycle = secondsToFrames(0.5);
    if (_elapsedFrames % cycle == 0) {
        Color c = _flashColors[(_elapsedFrames / cycle) % _flashColors.size()];
        // 只換底色，保留圖示
        for (auto& row : _icon) {
            for (auto& cell : row) cell.color = c;
        }
    }
}

bool Medicine::isExpired() const {
    return TimeObject::isExpired(MEDICINE_LIFETIME_SEC);
}
