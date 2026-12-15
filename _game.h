#ifndef _GAME_H
#define _GAME_H

#include "mainwindow.h"
#include "level.h"
#include "_turbar.h"

class Game: public Scene
{
private:
    //temp test
    //inline static QImage image;
private:
    enum GameState
    {
        prepare,
        pause,
        run1,
        run2,
        preview,
        lose,
        win
    };
    struct Block
    {
    public:

        int px = 0;
        int py = 0;
        int width = 0;
        int height = 0;

        bool isOccupied = false;
        bool isLegal = true;

    public:

        inline const QSize  Size()      const{ return {width, height}; }
        inline const QPoint Position()  const{ return {px, py}; }
        inline const QPoint Center()    const{ return {px + width/2, py + height/2}; }

        inline const int Left()     const{ return px; }
        inline const int Right()    const{ return px+width; }
        inline const int Top()      const{ return py; }
        inline const int Bottom()   const{ return py + height; }

        inline const QPoint LeftTop()       const{ return {px, py}; }
        inline const QPoint LeftBottom()    const{ return {px, py + height}; }
        inline const QPoint RightTop()      const{ return {px + width, py}; }
        inline const QPoint RightBottom()   const{ return {px + width, py + height}; }

    };

    inline static GameState state = prepare;
    inline static const Level* level = nullptr;

    inline static int Coin = 0;
    inline static int LevelHp = 10;
    inline static const std::string& BackGround()   { return level->levelName; };
    inline static const QPoint EndBlockPos()        { return level->EndPos; }
    inline static const QPoint SpawnBlockPos()      { return level->SpwanPos; }
    inline static const QSize BlockSize(){ return
            {MapRect.width() / level->size.width(),
            MapRect.height() / level->size.height()};
    }
    inline static const QSize MapSize()             { return level->size; }
    inline static QRect MapRect = {0, 0, 1920, 1080};
    inline static const QSize CoordinateSystemSize() { return {1920, 1080}; }
    inline static std::vector<std::vector<Block>> Map;
    inline static const Block& getBlock(int x, int y){ return Map[y][x]; }
    inline static void SetBlockState(int x, int y, bool flag) { Map[y][x].isOccupied = flag; }

    inline static const Level::Wave& Wave() { return level->waves[waveCounter]; }
    inline static int totalWave() { return level->waves.size(); }
    inline static int waveCounter = 0;
    inline static frame TimeCounter = 0;

    inline static QPainter* p = nullptr;
    inline static TurBar turBar;
    inline static QImage PauseButton = QImage(":/test/image/PauseButton");

    inline static QImage LoseMenu;
    inline static QImage WinMenu;
    inline static QImage StopMenu;

public:
    Game() = default;
    ~Game() = default;
    void Initial() override;
    void Clear();

    void FrameExcute(QPainter& painter) override;
    void ProcessMouse(QPoint pos) override;

    void Prepare();
    void Pause();
    void Run1();
    void Run2();
    void Preview();
    void Lose();
    void Win();

    void LoadLevel();

public:

    inline static bool ConsumeCoin  (int val)
    {
        if(Coin >= val)
        {
            Coin -= val;
            return true;
        }
        return false;
    }
    inline static void AddCoin      (int val)
    {
        Coin += val;
    }
    inline static void OnHurt       (int damage)
    {
        LevelHp -= damage;
        if(LevelHp <= 0)
        {
            LevelHp = 0;
            state = GameState::lose;
        }
    }
    inline static void ReCover      (int reVal)
    {
        LevelHp += reVal;
    }
    inline static QPointF BlockToPosition   (const QPoint BlockPos)
    {
        return getBlock(std::clamp<int>(BlockPos.x(), 0, MapSize().width() - 1), std::clamp<int>(BlockPos.y(), 0, MapSize().height() - 1)).Center();
    }
    inline static QPoint PositionToBlock    (const QPointF Pos)
    {
        int x = std::clamp<int>((Pos.x() - MapRect.x()) / BlockSize().width(), 0, MapSize().width() - 1);
        int y = std::clamp<int>((Pos.y() - MapRect.y()) / BlockSize().height(), 0, MapSize().height() - 1);
        return {x, y};
    }
    inline static bool AchieveEnd   (QPointF Pos)
    {
        return PositionToBlock(Pos) == QPointF{std::clamp<double>(EndBlockPos().x(), 0, MapSize().width() - 1), std::clamp<double>(EndBlockPos().y(), 0, MapSize().height() - 1)};
    }
};

#endif // _GAME_H
