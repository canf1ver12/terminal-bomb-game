#ifndef PLAYER_H
#define PLAYER_H

#include "gameObject.h"

class Player : public GameObject {
    public:
        Player(Icon icon, Icon ghostIcon, Position pos);
        // 清掉這幀的移動方向並更新鬼魂倒數
        void update() override;
        // 設置玩家移動方向
        void setDirection(Direction);
        // 依目前方向算出下一步的位置（能不能走由 GameManager 判斷）
        Position nextPosition() const;
        void moveTo(Position pos);
        // 變成鬼魂後的倒數
        void tick();
        // 踩到炸彈變成鬼魂型態
        void becomeGhost();
        // 玩家死亡
        void kill();
        // 吃到藥變回玩家
        void recover();
        // 判斷玩家是不是死了
        bool isDead() const;
        // 判斷玩家是否為鬼魂狀態
        bool isInGhostForm() const;
        // 鬼魂狀態剩下的秒數
        int ghostSecondsLeft() const;
        // 收集到的星星
        void addStar();
        int stars() const;

    private:
        // 移動方向
        Direction _dir;
        bool _isGhost;
        // 變成鬼魂狀態之後的倒數（幀）
        int _ghostFramesLeft;
        bool _isAlive;
        int _stars;
        // 一般和鬼魂狀態的外觀
        Icon _normalIcon;
        Icon _ghostIcon;
};

#endif
