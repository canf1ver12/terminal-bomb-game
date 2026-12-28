#include "gameManager.h"
#include "gameObjectFactory.h"
#include "environment.h"
#include <algorithm>
#include <cstdio>
#include <queue>

GameManager::GameManager(int playerCount) : _rng(std::random_device{}()), _frames(0) {
    // 先蓋牆，其他物件再依序放在空格上，避免開局就重疊
    buildWalls();
    for (int i = 0; i < playerCount; i++) {
        _players.push_back(SimpleGameObjectFactory::playerObject(i, randomEmptyPosition()));
    }
    _star = SimpleGameObjectFactory::starObject(randomEmptyPosition());
    for (int i = 0; i < INITIAL_BOMB_COUNT; i++) {
        _bombs.push_back(SimpleGameObjectFactory::bombObject(randomEmptyPosition()));
    }
}

void GameManager::buildWalls() {
    std::uniform_int_distribution<int> lengthDist(3, 6);
    std::bernoulli_distribution horizontalDist(0.5);
    do {
        _wallGrid.assign(GAME_WINDOW_HEIGHT, std::vector<bool>(GAME_WINDOW_WIDTH, false));
        for (int i = 0; i < WALL_SEGMENTS; i++) {
            Position pos = randomPosition();
            bool horizontal = horizontalDist(_rng);
            int length = lengthDist(_rng);
            for (int k = 0; k < length && isInside(pos); k++) {
                _wallGrid[pos.y()][pos.x()] = true;
                if (horizontal) pos.x()++; else pos.y()++;
            }
        }
    } while (!allFloorConnected());

    for (int y = 0; y < GAME_WINDOW_HEIGHT; y++) {
        for (int x = 0; x < GAME_WINDOW_WIDTH; x++) {
            if (_wallGrid[y][x]) _walls.push_back(SimpleGameObjectFactory::wallObject(Position(x, y)));
        }
    }
}

bool GameManager::allFloorConnected() const {
    // 從任一空地 BFS，看能不能走到所有空地
    int floorCount = 0;
    Position start;
    for (int y = 0; y < GAME_WINDOW_HEIGHT; y++) {
        for (int x = 0; x < GAME_WINDOW_WIDTH; x++) {
            if (!_wallGrid[y][x]) {
                ++floorCount;
                start = Position(x, y);
            }
        }
    }

    std::vector<std::vector<bool>> visited(GAME_WINDOW_HEIGHT, std::vector<bool>(GAME_WINDOW_WIDTH, false));
    std::queue<Position> queue;
    queue.push(start);
    visited[start.y()][start.x()] = true;
    int reached = 0;
    const Position steps[] = {Position(1, 0), Position(-1, 0), Position(0, 1), Position(0, -1)};
    while (!queue.empty()) {
        Position cur = queue.front();
        queue.pop();
        ++reached;
        for (Position step : steps) {
            Position next(cur.x() + step.x(), cur.y() + step.y());
            if (isInside(next) && !isWall(next) && !visited[next.y()][next.x()]) {
                visited[next.y()][next.x()] = true;
                queue.push(next);
            }
        }
    }
    return reached == floorCount;
}

void GameManager::handleInput(int playerIndex, Direction dir) {
    _players[playerIndex]->setDirection(dir);
}

void GameManager::update() {
    ++_frames;
    movePlayers();
    for (auto& p : _players) {
        p->update();
    }
    _star->update();
    for (auto& b : _bombs) {
        b->update();
    }
    for (auto& m : _medicines) {
        m->update();
    }
    _medicines.erase(std::remove_if(_medicines.begin(), _medicines.end(),
                                    [](const std::unique_ptr<Medicine>& m) { return m->isExpired(); }),
                     _medicines.end());
    refreshBombs();
    for (auto& p : _players) {
        handleCollisions(*p);
    }
}

void GameManager::movePlayers() {
    for (auto& p : _players) {
        Position next = p->nextPosition();
        if (next == p->getPosition() || !isInside(next) || isWall(next)) continue;

        bool blocked = false;
        for (const auto& other : _players) {
            if (other != p && other->getPosition() == next) blocked = true;
        }
        if (!blocked) p->moveTo(next);
    }
}

void GameManager::handleCollisions(Player& player) {
    for (auto& b : _bombs) {
        if (player.getPosition() != b->getPosition()) continue;

        if (player.isInGhostForm()) {
            player.kill();
        } else {
            player.becomeGhost();
            // 炸彈爆炸後移到別處，避免玩家下一幀還站在同一顆炸彈上被直接殺死
            b->refresh(randomEmptyPosition());
            _medicines.push_back(SimpleGameObjectFactory::medicineObject(randomEmptyPosition()));
        }
        break;
    }

    if (player.isInGhostForm()) {
        for (auto it = _medicines.begin(); it != _medicines.end(); ++it) {
            if ((*it)->getPosition() == player.getPosition()) {
                player.recover();
                _medicines.erase(it);
                break;
            }
        }
    }

    // 鬼魂不能吃星星，要先吃藥復活
    if (!player.isInGhostForm() && player.getPosition() == _star->getPosition()) {
        player.addStar();
        if (player.stars() < STAR_TARGET) {
            _star->refreshStar(randomEmptyPosition());
            _bombs.push_back(SimpleGameObjectFactory::bombObject(randomEmptyPosition()));
        }
    }
}

void GameManager::refreshBombs() {
    for (auto& b : _bombs) {
        if (b->isExpired()) {
            // 換位置
            b->refresh(randomEmptyPosition());
        }
    }
}

bool GameManager::isInside(Position pos) const {
    return pos.x() >= 0 && pos.x() < GAME_WINDOW_WIDTH && pos.y() >= 0 && pos.y() < GAME_WINDOW_HEIGHT;
}

bool GameManager::isWall(Position pos) const {
    return _wallGrid[pos.y()][pos.x()];
}

bool GameManager::isOccupied(Position pos) const {
    if (isWall(pos)) return true;
    if (_star && pos == _star->getPosition()) return true;
    for (const auto& p : _players) {
        if (pos == p->getPosition()) return true;
    }
    for (const auto& m : _medicines) {
        if (pos == m->getPosition()) return true;
    }
    for (const auto& b : _bombs) {
        if (pos == b->getPosition()) return true;
    }
    return false;
}

Position GameManager::randomPosition() {
    std::uniform_int_distribution<int> distX(0, GAME_WINDOW_WIDTH - 1);
    std::uniform_int_distribution<int> distY(0, GAME_WINDOW_HEIGHT - 1);
    return Position(distX(_rng), distY(_rng));
}

Position GameManager::randomEmptyPosition() {
    Position pos = randomPosition();
    while (isOccupied(pos)) {
        pos = randomPosition();
    }
    return pos;
}

std::vector<std::string> GameManager::sidePanel() const {
    std::vector<std::string> lines;
    char buf[64];

    lines.push_back("💣 炸彈大作戰");
    lines.push_back(_players.size() == 1 ? "單人模式" : "雙人對戰");
    lines.push_back("");
    std::snprintf(buf, sizeof(buf), "時間  %.1f 秒", elapsedSeconds());
    lines.push_back(buf);
    lines.push_back("炸彈  " + std::to_string(_bombs.size()) + " 顆");
    lines.push_back("");

    for (std::size_t i = 0; i < _players.size(); i++) {
        const Player& p = *_players[i];
        std::string name = "P" + std::to_string(i + 1) + " " + p.getIcon()[0][0].ascii;
        lines.push_back(name + "  ⭐ " + std::to_string(p.stars()) + "/" + std::to_string(STAR_TARGET));

        std::string state;
        if (p.isDead()) {
            state = "   💀 陣亡";
        } else if (p.isInGhostForm()) {
            state = "   鬼魂！剩 " + std::to_string(p.ghostSecondsLeft()) + " 秒找 💊";
        } else {
            state = "   正常";
        }
        lines.push_back(state);
        lines.push_back("");
    }

    lines.push_back("操作");
    if (_players.size() == 1) {
        lines.push_back("  WASD 或方向鍵 移動");
    } else {
        lines.push_back("  P1  W A S D");
        lines.push_back("  P2  方向鍵");
    }
    lines.push_back("  ESC 離開");
    return lines;
}

void GameManager::updateView(View& view) {
    for (const auto& w : _walls) view.updateGameObject(w.get());
    view.updateGameObject(_star.get());
    for (const auto& b : _bombs) view.updateGameObject(b.get());
    for (const auto& m : _medicines) view.updateGameObject(m.get());
    // 玩家最後畫，確保永遠看得到
    for (const auto& p : _players) view.updateGameObject(p.get());
    view.setSidePanel(sidePanel());
}

bool GameManager::isOver() const {
    for (const auto& p : _players) {
        if (p->isDead() || p->stars() >= STAR_TARGET) return true;
    }
    return false;
}

int GameManager::winner() const {
    for (std::size_t i = 0; i < _players.size(); i++) {
        if (_players[i]->stars() >= STAR_TARGET && !_players[i]->isDead()) return static_cast<int>(i);
    }
    // 雙人模式只有一個人陣亡時，另一個人獲勝
    if (_players.size() == 2) {
        bool dead0 = _players[0]->isDead();
        bool dead1 = _players[1]->isDead();
        if (dead0 && !dead1) return 1;
        if (dead1 && !dead0) return 0;
    }
    return -1;
}

int GameManager::playerCount() const {
    return static_cast<int>(_players.size());
}

int GameManager::stars(int playerIndex) const {
    return _players[playerIndex]->stars();
}

double GameManager::elapsedSeconds() const {
    return _frames * SPF;
}
