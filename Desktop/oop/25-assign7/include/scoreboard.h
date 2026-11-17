#ifndef SCOREBOARD_H
#define SCOREBOARD_H

#include <string>
#include <vector>

// 單人模式的過關時間排行榜，存在檔案裡
class Scoreboard {
public:
    explicit Scoreboard(std::string path = defaultPath());
    // 加入一筆過關時間，回傳名次（從 1 開始），沒進榜回傳 0
    int add(double seconds);
    const std::vector<double>& top() const;
    static std::string defaultPath();
    static constexpr std::size_t MAX_ENTRIES = 5;
private:
    void load();
    void save() const;
    std::string _path;
    std::vector<double> _times;
};

#endif
