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

int read_input() {
    fflush(stdout);
    char buf[4096]; // maximum input buffer
    int n = read(STDIN_FILENO, buf, sizeof(buf));
    return n > 0 ? buf[n - 1] : -1;
}

} // namespace

Controller::Controller(View& view) : _view(view){
}

void Controller::run() {
    // initial setup
    std::cin.tie(0);
    std::ios::sync_with_stdio(0);
    configure_terminal();

    using Clock = std::chrono::steady_clock;
    const auto frameDuration =
        std::chrono::duration_cast<Clock::duration>(std::chrono::duration<double>(SPF));

    // Main loop
    while (true) {
        auto start = Clock::now();
        int input = read_input();
        // ESC to exit program
        if(input==27)break;

        Direction dir = inputToDir(input);
        if (dir != NONE){
            _game.handleInput(dir);
        }

        _game.update();
        _view.resetLatest();
        _game.updateView(_view);
        _view.render();

        if (_game.isGameOver()) {
            std::cout << "\nGame Over. You lose.\n" << std::flush;
            break;
        }
        if (_game.isWin()) {
            std::cout << "\nYou Win!\n" << std::flush;
            break;
        }

        // frame rate normalization
        std::this_thread::sleep_until(start + frameDuration);
    }
}

Direction Controller::inputToDir(int keyInput){
    if(keyInput == 'w' || keyInput == 'W'){
        return UP;
    }
    if(keyInput == 'a' || keyInput == 'A'){
        return LEFT;
    }
    if(keyInput == 's' || keyInput == 'S'){
        return DOWN;
    }
    if(keyInput == 'd' || keyInput == 'D'){
        return RIGHT;
    }
    return NONE;
}
