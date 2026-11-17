#ifndef VIEW_H
#define VIEW_H
#include "unit.h"
#include "gameObject.h"
#include <string>
#include <vector>
#include <utility>

class View{
public:
    View();
    void render();
    void updateGameObject(GameObject*);
    // 地圖右邊的計分板，每個元素是一行
    void setSidePanel(const std::vector<std::string>& lines);
    void resetLatest();
private:
    int _termWidth;
    int _termHeight;
    std::vector<std::vector<std::string>> latest_map, last_map;
    std::vector<std::vector<Color>>       latest_bg_color, last_bg_color;
    std::vector<std::string> latest_panel, last_panel;
    static std::pair<int, int> get_terminal_size();
};

#endif
