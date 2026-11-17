#include "gameManager.h"
#include "gameObjectFactory.h"
#include "environment.h"

GameManager::GameManager() : _rng(std::random_device{}()), _score(0) {
    // 依序建立物件，每個都放在空格上，避免開局就重疊
    _player = SimpleGameObjectFactory::playerObject(randomPosition());
    _star = SimpleGameObjectFactory::starObject(randomEmptyPosition());
    for (int i = 0; i < BOMB_COUNT; i++) {
        _bombs.push_back(SimpleGameObjectFactory::bombObject(randomEmptyPosition()));
    }
}

void GameManager::handleInput(Direction dir) {
    _player->setDirection(dir);
}

void GameManager::update() {
    _player->update();
    _star->update();
    for (auto& b : _bombs){
        b->update();
    }
    if (_medicine) {
        _medicine->update();
        if (_medicine->isExpired()){
            removeMedicine();
        }
    }
    refreshBombs();
    handleCollisions();
}

void GameManager::handleCollisions() {
    for (auto& b : _bombs) {
        if (_player->getPosition() != b->getPosition()) continue;

        if (_player->isInGhostForm()) {
            _player->kill();
        } else {
            _player->becomeGhost();
            // 炸彈爆炸後移到別處，避免玩家下一幀還站在同一顆炸彈上被直接殺死
            b->refresh(randomEmptyPosition());
            if (!_medicine){
                spawnMedicine();
            }
        }
        break;
    }

    if (_medicine && _player->isInGhostForm() && _player->getPosition() == _medicine->getPosition()) {
        _player->recover();
        removeMedicine();
    }

    if (_player->getPosition() == _star->getPosition()) {
        ++_score;
        if (_score < STAR_TARGET) {
            _star->refreshStar(randomEmptyPosition());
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

void GameManager::spawnMedicine() {
    _medicine = SimpleGameObjectFactory::medicineObject(randomEmptyPosition());
}

void GameManager::removeMedicine() {
    _medicine.reset();
}

bool GameManager::isOccupied(Position pos) const {
    if (_player && pos == _player->getPosition()) return true;
    if (_star && pos == _star->getPosition()) return true;
    if (_medicine && pos == _medicine->getPosition()) return true;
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

std::string GameManager::statusText() const {
    std::string status = "Stars: " + std::to_string(_score) + "/" + std::to_string(STAR_TARGET);
    if (_player->isInGhostForm()) {
        status += "  GHOST! Find the medicine in " + std::to_string(_player->ghostSecondsLeft()) + "s";
    }
    return status;
}

void GameManager::updateView(View& view) {
    view.updateGameObject(_star.get());
    for (const auto& b : _bombs) view.updateGameObject(b.get());
    if (_medicine) view.updateGameObject(_medicine.get());
    // 玩家最後畫，確保永遠看得到
    view.updateGameObject(_player.get());
    view.setStatus(statusText());
}

bool GameManager::isGameOver() const {
    return _player->isDead();
}

bool GameManager::isWin() const {
    return _score >= STAR_TARGET;
}
