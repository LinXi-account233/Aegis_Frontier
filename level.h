#ifndef LEVEL_H
#define LEVEL_H

#include "_framework.h"

class Level
{
public:
    struct SpwanInfo
    {
        frame spawnTime = 60;

        std::string monName = "Untitled";
    };
    struct Wave
    {
        std::vector<SpwanInfo> spawnQueen;
        frame duration = 600;
    };
    typedef std::vector<QPoint> Path;

public:
    Level() = default;
    void Load(std::stringstream& ssteam);

    QSize size = {20, 10};
    QRect rect = {0, 0, 1920, 1080};
    QPoint SpwanPos = {1, 5};
    QPoint EndPos = {9, 5};

    std::vector<Path> paths;
    int levelHp = 10;
    int initialGold = 100;

    std::vector<Wave> waves;
    std::string levelName = "UntitledLevel";

};

class LevelFactory
{
    friend class LevelChooseInterface;
private:

    inline static std::vector<Level> levels;
    inline static int index = 0;
    inline static std::map<std::string, QImage> LevelImageResources;

public:
    static void Initial();
    static void Update();

    inline static const void SetCurrentLevel(const int i = -1)
    {
        if(i == -1)
        {
            index = std::min<int>(index + 1, levels.size() - 1);
            return;
        }
        if(!(0 <= i && i < levels.size()))
        {
            throw "wrong index when set";
        }
        index = i;
    }
    inline static const Level& GetCurrentLevel()
    {
        if(!(0 <= index && index < levels.size()))
        {
            throw "wrong index when get";
        }
        return levels[index];
    }
    inline static const QImage& GetImage(const std::string& name)
    {
        return LevelImageResources[name];
    }


};

#endif // LEVEL_H
