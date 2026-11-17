#ifndef BOMB_H
#define BOMB_H

#include "timeObject.h"

class Bomb : public TimeObject {
    public:
        Bomb(Icon icon, Position pos);
        // 判斷時間是否結束需要更換炸彈位置
        bool isExpired() const;
        // 移到新位置並重新計時
        void refresh(Position pos);
};

#endif
