#ifndef MONSTER_H
#define MONSTER_H

#include "_framework.h"

class Game;

class Monster;
class ModMonster;
class MonFactory;
template <typename T> class IModMonster;



struct MonType
{
    friend class ::Game;
    friend class MonFactory;
    template<typename T> friend class IModMonster;

private:

    bool isSingle = true;

public:

    int ID = -1;
    std::string Texture = "DefaultTexture";
    frame MaxAnimation = 1;
    frame AnimationFramePerLogicFrame = 60;

    int Value = 10;
};



class Monster final{
private:

    friend class ::Game;
    friend class MonFactory;

    int flag = -1;
    inline void Initial()
    {
        active = true;
        ActiveCounter = 0;

        animation = true;
        AnimationCounter = 0;
        AnimationFrameCounter = 0;

        show = true;
        ShowCounter = 0;

        height = 16;
        width = 16;

        target = -1;
        //int px = -1;
        //int py = -1;
        old_px = -1;
        old_py = -1;

        speed = 0;
        old_speed = 0;
        direction = 1;  //1:向右, -1:向左
        old_direction = 1;
        rotation = 0;
        old_rotation = 0;


        maxHp = 100;
        hp = 100;
    }

public:

    MonType type;

    bool active = false;
    frame ActiveCounter = 0;

    bool animation = false;
    frame AnimationCounter = 0;
    frame AnimationFrameCounter = 0;

    bool show = false;
    frame ShowCounter = 0;

    float height = 16;
    float width = 16;

    float px = -1;
    float py = -1;
    float old_px = -1;
    float old_py = -1;

    int target = -1;

    float speed = 0;
    float old_speed = 0;
    int direction = 1;  //1:向右, -1:向左
    int old_direction = 1;
    float rotation = 0;
    float old_rotation = 0;


    int maxHp = 100;
    int hp = 100;

    std::vector<QPoint> pathPoints;

    float ai[3] = {0.0f, 0.0f, 0.0f};

public:

    inline QSizeF Size() { return {width, height}; }
    inline QPointF Position() { return {px, py}; }
    inline QPointF Center() { return {px + width/2, py - height/2}; }

    inline float Left() { return px; }
    inline float Right() { return px+width; }
    inline float Top() { return py - height; }
    inline float Bottom() { return py; }

    inline QPointF LeftTop() { return {px, py - height}; }
    inline QPointF LeftBottom() { return {px, py}; }
    inline QPointF RightTop() { return {px + width, py - height}; }
    inline QPointF RightBottom() { return {px + width, py}; }

};



class ModMonster
{
    friend class MonFactory;
private:

protected:

    virtual void placementClone(ModMonster*&) = 0;
    virtual void newClone(ModMonster*&) = 0;

protected:

    virtual void DrawSelf(Monster& self, QPainter& painter);

    virtual void DrawHealthBar(Monster& self, QPainter& painter);

    virtual void Kill(Monster& self);

    virtual void Hind(Monster& self);

public:

    virtual ~ModMonster() = default;

    virtual void SetDefaults(Monster& self);

    virtual void SetStaticDefaults(MonType& type);

    virtual void AI(Monster& self);

    virtual void Draw(Monster& self, QPainter& painter);

    virtual void OnHit(Monster& self, int damage);

};



class MonFactory final
{
    template<typename T>
    friend class IModMonster;
    friend class Game;

private:

    inline static std::vector<Monster> MonsterPool;
    inline static std::vector<ModMonster*> ModMonsterPool;
    inline static std::vector<ModMonster*> ModMonsterID;
    inline static std::vector<MonType> Types;
    //std::map<std::string, MonType, ModMonster*> test;
    inline static std::unordered_map<std::string, QImage> MonImageResources;

private:

    static int FindNewSpacce();

public:

    inline static bool noAliveMonster()
    {
        for(auto& mon: MonsterPool)
        {
            if(mon.active)
                return false;
        }
        return true;
    }

    static void Initial();
    static void Clear();
    static void NewMonster(
        MonType type,
        int posX,
        int posY,
        const std::vector<QPoint>& pathPoints,
        float ai0 = 0.0f,
        float ai1 = 0.0f,
        float ai2 = 0.0f);

    static void PreUpDate();
    static void UpDate();
    static void Draw(QPainter& painter);
    inline static const QImage& GetImage(std::string& texture)
    {
        return MonImageResources[texture];
    }

    template <typename T>
    static MonType TypeInfo()
    {
        return IModMonster<T>::typeInfo;
    }
    template <typename T>
    static void NewMonster(int posX, int posY)
    {
        NewMonster(TypeInfo<T>(), posX,posY);
    }
};

template <typename T>
class IModMonster: public ModMonster{
    friend MonFactory;
private:
    void placementClone(ModMonster*& ptr) override { new (ptr) T(); }
    void newClone(ModMonster*& ptr) override { ptr = new T(); }
    inline static MonType Regist()
    {
        static bool registed = false;

        if(registed)
        {
            return {};
        }

        MonType res;

        //注册ID
        res.ID = MonFactory::ModMonsterID.size();
        MonFactory::ModMonsterID.push_back(new T());
        MonFactory::ModMonsterID.back()->SetStaticDefaults(res);
        //注册资源
        if(MonFactory::MonImageResources.find(res.Texture) == MonFactory::MonImageResources.end())
        {
            MonFactory::MonImageResources.insert({res.Texture, QImage(res.Texture.c_str())});
        }
        res.isSingle = sizeof(T) == sizeof(ModMonster);

        registed = true;
        MonFactory::Types.push_back(res);

        return res;
    }

public:
    virtual ~IModMonster() override = default;
    inline static const MonType typeInfo = Regist();

};




//int m3id = registerMonster("m3", {}, {});

#endif // MONSTER_H
