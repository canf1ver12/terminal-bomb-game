#ifndef GAMEMANAGER_H
#define GAMEMANAGER_H

#include "player.h"
#include "bomb.h"
#include "star.h"
#include "medicine.h"
#include "view.h"
#include <memory>
#include <random>
#include <string>
#include <vector>

class GameManager {
public:
    GameManager();

    void handleInput(Direction dir);
    void update();
    void updateView(View& view);

    bool isGameOver() const;
    bool isWin() const;

private:
    std::mt19937 _rng;

    std::unique_ptr<Player> _player;
    std::vector<std::unique_ptr<Bomb>> _bombs;
    std::unique_ptr<Star> _star;
    std::unique_ptr<Medicine> _medicine;

    int _score;
    // 需要吃到幾顆星星
    static constexpr int STAR_TARGET = 5;
    static constexpr int BOMB_COUNT = 3;
    // 處理碰撞
    void handleCollisions();
    // 更新炸彈掉落位置
    void refreshBombs();
    // 變成鬼魂時生成藥
    void spawnMedicine();
    // 將藥移除
    void removeMedicine();
    // 這格是否已經有物件
    bool isOccupied(Position pos) const;
    Position randomPosition();
    // 尋找空位避免隨機產生時發生兩個物件剛好在同一格的情形
    Position randomEmptyPosition();
    // 顯示在地圖下方的狀態列
    std::string statusText() const;
};

#endif
