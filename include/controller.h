#ifndef CONTROLLER_H
#define CONTROLLER_H

#include "view.h"
#include "gameManager.h"
#include "scoreboard.h"

class Controller{

public:
    Controller(View&);
    void run();
private:
    // 顯示選單，回傳玩家人數；按 ESC 回傳 0
    int chooseMode();
    // 主迴圈，回傳 false 表示玩家中途按 ESC 離開
    bool playGame(GameManager& game);
    void showResult(const GameManager& game);
    void printLeaderboard(int highlightRank);

    Scoreboard _scoreboard;

    // View
    View& _view;
};

#endif
