#ifndef CONTROLLER_H
#define CONTROLLER_H

#include "view.h"
#include "gameManager.h"

class Controller{

public:
    Controller(View&);
    void run();
private:
    Direction inputToDir(int keyInput);
    GameManager _game;

    // View
    View& _view;
};

#endif
