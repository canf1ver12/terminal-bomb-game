#include "scoreboard.h"
#include <algorithm>
#include <cstdlib>
#include <fstream>

Scoreboard::Scoreboard(std::string path) : _path(std::move(path)) {
    load();
}

std::string Scoreboard::defaultPath() {
    const char* home = std::getenv("HOME");
    return std::string(home ? home : ".") + "/.bomb_game_scores";
}

int Scoreboard::add(double seconds) {
    auto it = std::upper_bound(_times.begin(), _times.end(), seconds);
    int rank = static_cast<int>(it - _times.begin()) + 1;
    if (rank > static_cast<int>(MAX_ENTRIES)) return 0;
    _times.insert(it, seconds);
    if (_times.size() > MAX_ENTRIES) _times.resize(MAX_ENTRIES);
    save();
    return rank;
}

const std::vector<double>& Scoreboard::top() const {
    return _times;
}

void Scoreboard::load() {
    std::ifstream in(_path);
    double t;
    while (in >> t) _times.push_back(t);
    std::sort(_times.begin(), _times.end());
    if (_times.size() > MAX_ENTRIES) _times.resize(MAX_ENTRIES);
}

void Scoreboard::save() const {
    std::ofstream out(_path);
    for (double t : _times) out << t << '\n';
}
