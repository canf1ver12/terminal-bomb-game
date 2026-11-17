#ifndef ENVIRONMENT_H
#define ENVIRONMENT_H

constexpr int GAME_WINDOW_WIDTH = 20;
constexpr int GAME_WINDOW_HEIGHT = 20;

constexpr int GAME_WINDOW_CELL_WIDTH = 2;
constexpr int WINDOW_PIXEL_WIDTH = GAME_WINDOW_WIDTH * GAME_WINDOW_CELL_WIDTH;
constexpr int WINDOW_PIXEL_HEIGHT = GAME_WINDOW_HEIGHT;

constexpr double SPF = 0.1; // Second Per Frame

// 遊戲中的時間設定（秒）
constexpr double BOMB_LIFETIME_SEC = 5.0;
constexpr double GHOST_DURATION_SEC = 10.0;
constexpr double MEDICINE_LIFETIME_SEC = GHOST_DURATION_SEC;

// 把秒數換成幀數，所有計時都以幀為單位
constexpr int secondsToFrames(double sec) { return static_cast<int>(sec / SPF + 0.5); }

#endif
