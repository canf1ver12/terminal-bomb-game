#include <iostream>
#include <thread>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <unistd.h>
#include <termios.h>
#include "environment.h"
#include "controller.h"

namespace {

struct termios old_termios, new_termios;

void reset_terminal() {
    printf("\033[m"); // reset color changes
    printf("\033[?25h"); // show cursor
    fflush(stdout);
    tcsetattr(STDIN_FILENO, TCSANOW, &old_termios);
}

// terminal initial configuration setup
void configure_terminal() {
    tcgetattr(STDIN_FILENO, &old_termios);
    new_termios = old_termios; // save it to be able to reset on exit

    new_termios.c_lflag &= ~(ICANON | ECHO); // turn off echo + non-canonical mode
    new_termios.c_cc[VMIN] = 0;
    new_termios.c_cc[VTIME] = 0;

    tcsetattr(STDIN_FILENO, TCSANOW, &new_termios);

    printf("\033[?25l"); // hide cursor
    std::atexit(reset_terminal);
}

// 這一幀讀到的所有按鍵
struct FrameInput {
    bool quit = false;
    char lastChar = 0;
    Direction wasd = NONE;
    Direction arrow = NONE;
};

Direction wasdToDir(char key) {
    switch (key) {
        case 'w': case 'W': return UP;
        case 'a': case 'A': return LEFT;
        case 's': case 'S': return DOWN;
        case 'd': case 'D': return RIGHT;
        default: return NONE;
    }
}

Direction arrowToDir(char code) {
    switch (code) {
        case 'A': return UP;
        case 'B': return DOWN;
        case 'C': return RIGHT;
        case 'D': return LEFT;
        default: return NONE;
    }
}

// 方向鍵會送出 ESC [ A~D 三個字元，要和單獨的 ESC 分開
FrameInput read_input() {
    fflush(stdout);
    std::cout << std::flush;
    char buf[4096]; // maximum input buffer
    int n = read(STDIN_FILENO, buf, sizeof(buf));
    FrameInput input;
    for (int i = 0; i < n; ++i) {
        if (buf[i] == 27) {
            if (i + 2 < n && (buf[i + 1] == '[' || buf[i + 1] == 'O')) {
                Direction dir = arrowToDir(buf[i + 2]);
                if (dir != NONE) input.arrow = dir;
                i += 2;
            } else {
                input.quit = true;
            }
            continue;
        }
        input.lastChar = buf[i];
        Direction dir = wasdToDir(buf[i]);
        if (dir != NONE) input.wasd = dir;
    }
    return input;
}

} // namespace

Controller::Controller(View& view) : _view(view){
}

void Controller::run() {
    // initial setup
    std::cin.tie(0);
    std::ios::sync_with_stdio(0);
    configure_terminal();

    int playerCount = chooseMode();
    if (playerCount == 0) return;

    GameManager game(playerCount);
    if (playGame(game)) {
        showResult(game);
    }
}

int Controller::chooseMode() {
    std::cout << "\033[2J\033[H"
              << "  💣 炸彈大作戰 💣\n\n"
              << "  在有圍牆的地圖上收集 " << GameManager::STAR_TARGET << " 顆 ⭐，小心 💣！\n"
              << "  踩到炸彈會變成鬼魂，要在 " << static_cast<int>(GHOST_DURATION_SEC)
              << " 秒內吃到 💊 才能復活。\n\n"
              << "  [1] 單人模式（挑戰最快過關時間）\n"
              << "  [2] 雙人對戰（P1 用 WASD，P2 用方向鍵，先拿到 "
              << GameManager::STAR_TARGET << " 顆的人贏）\n"
              << "  [ESC] 離開\n\n";
    printLeaderboard(0);

    while (true) {
        FrameInput input = read_input();
        if (input.quit) return 0;
        if (input.lastChar == '1') return 1;
        if (input.lastChar == '2') return 2;
        std::this_thread::sleep_for(std::chrono::milliseconds(30));
    }
}

bool Controller::playGame(GameManager& game) {
    using Clock = std::chrono::steady_clock;
    const auto frameDuration =
        std::chrono::duration_cast<Clock::duration>(std::chrono::duration<double>(SPF));

    // Main loop
    while (true) {
        auto start = Clock::now();
        FrameInput input = read_input();
        // ESC to exit program
        if (input.quit) return false;

        if (game.playerCount() == 1) {
            // 單人模式 WASD 和方向鍵都能用
            Direction dir = input.wasd != NONE ? input.wasd : input.arrow;
            if (dir != NONE) game.handleInput(0, dir);
        } else {
            if (input.wasd != NONE) game.handleInput(0, input.wasd);
            if (input.arrow != NONE) game.handleInput(1, input.arrow);
        }

        game.update();
        _view.resetLatest();
        game.updateView(_view);
        _view.render();

        if (game.isOver()) return true;

        // frame rate normalization
        std::this_thread::sleep_until(start + frameDuration);
    }
}

void Controller::showResult(const GameManager& game) {
    int winner = game.winner();
    char time[32];
    std::snprintf(time, sizeof(time), "%.1f", game.elapsedSeconds());
    std::cout << "\n";

    if (game.playerCount() == 1) {
        if (winner == 0) {
            int rank = _scoreboard.add(game.elapsedSeconds());
            std::cout << "  🏆 過關！用時 " << time << " 秒";
            if (rank == 1) std::cout << "，新紀錄！";
            else if (rank > 0) std::cout << "，排行榜第 " << rank << " 名！";
            std::cout << "\n\n";
            printLeaderboard(rank);
        } else {
            std::cout << "  💀 Game Over！收集了 " << game.stars(0) << " 顆星星，撐了 " << time << " 秒\n\n";
            printLeaderboard(0);
        }
    } else {
        if (winner >= 0) {
            std::cout << "  🏆 P" << winner + 1 << " 獲勝！";
        } else {
            std::cout << "  🤝 平手！";
        }
        std::cout << "  比數 P1 " << game.stars(0) << " : " << game.stars(1) << " P2\n\n";
    }
    std::cout << std::flush;
}

void Controller::printLeaderboard(int highlightRank) {
    std::cout << "  🏆 單人排行榜（最快過關時間）\n";
    const auto& times = _scoreboard.top();
    if (times.empty()) {
        std::cout << "     還沒有紀錄\n";
    }
    for (std::size_t i = 0; i < times.size(); i++) {
        char line[64];
        std::snprintf(line, sizeof(line), "     %zu. %6.1f 秒", i + 1, times[i]);
        std::cout << line;
        if (static_cast<int>(i) + 1 == highlightRank) std::cout << "  ← 你";
        std::cout << "\n";
    }
    std::cout << std::flush;
}
