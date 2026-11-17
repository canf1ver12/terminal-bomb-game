#ifndef GAMEMANAGER_H
#define GAMEMANAGER_H

#include "player.h"
#include "bomb.h"
#include "star.h"
#include "medicine.h"
#include "wall.h"
#include "view.h"
#include <memory>
#include <random>
#include <string>
#include <vector>

class GameManager {
public:
    // playerCount 為 1（單人）或 2（雙人對戰）
    explicit GameManager(int playerCount);

    void handleInput(int playerIndex, Direction dir);
    void update();
    void updateView(View& view);

    bool isOver() const;
    // 獲勝的玩家編號，-1 表示沒有人贏（單人輸掉或雙人平手）
    int winner() const;
    int playerCount() const;
    int stars(int playerIndex) const;
    double elapsedSeconds() const;

    // 需要吃到幾顆星星
    static constexpr int STAR_TARGET = 10;

private:
    std::mt19937 _rng;

    std::vector<std::vector<bool>> _wallGrid;
    std::vector<std::unique_ptr<Wall>> _walls;
    std::vector<std::unique_ptr<Player>> _players;
    std::vector<std::unique_ptr<Bomb>> _bombs;
    std::unique_ptr<Star> _star;
    std::vector<std::unique_ptr<Medicine>> _medicines;

    int _frames;
    // 開局炸彈數，之後每吃一顆星星多一顆
    static constexpr int INITIAL_BOMB_COUNT = 5;
    // 圍牆段數，每段長 3~6 格
    static constexpr int WALL_SEGMENTS = 12;

    // 隨機產生圍牆，並確保所有空地都走得到
    void buildWalls();
    bool allFloorConnected() const;
    // 依玩家方向移動，撞到牆、邊界或另一位玩家就不動
    void movePlayers();
    // 處理碰撞
    void handleCollisions(Player& player);
    // 更新炸彈掉落位置
    void refreshBombs();
    bool isInside(Position pos) const;
    bool isWall(Position pos) const;
    // 這格是否已經有物件
    bool isOccupied(Position pos) const;
    Position randomPosition();
    // 尋找空位避免隨機產生時發生兩個物件剛好在同一格的情形
    Position randomEmptyPosition();
    // 顯示在地圖右邊的計分板
    std::vector<std::string> sidePanel() const;
};

#endif
