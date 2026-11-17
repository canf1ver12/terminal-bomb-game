#ifndef STAR_H
#define STAR_H

#include "gameObject.h"

class Star : public GameObject {
public:
    Star(Icon icon, Position pos);
    // 被收集後移到新位置
    void refreshStar(Position pos);
};

#endif
