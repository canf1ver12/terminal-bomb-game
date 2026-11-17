#ifndef TIME_OBJECT_H
#define TIME_OBJECT_H
#include "gameObject.h"

// 有倒數計時的object
class TimeObject : public GameObject {
public:
    TimeObject(Icon icon, Position pos);
    // 每幀呼叫一次，推進計時
    void update() override;
    // 重設倒數計時
    void resetTimer();
protected:
    // 檢查是否已經超過倒數時間（秒）
    bool isExpired(double limitSec) const;
    // 用來計時（經過的幀數）
    int _elapsedFrames;
};

#endif
