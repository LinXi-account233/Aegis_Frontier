#ifndef TURRENT_H
#define TURRENT_H

#include "_framework.h"

class Game;
class TurBar;
namespace AppTurrent {
template<typename T> class ITurrent;
//---TurType---//
struct TurType
{
    friend class ::Game;
    friend class TurFactory;
    template<typename T> friend class ITurrent;
private:

    bool isSingle = true;

public:

    int ID = -1;
    frame MaxAnimation = 1;
    frame ShowFramePerAnimationFrame = 5;
    int price = 10;
    std::string Name = "Untitled";
    std::string ProName = "Defaults";//"Null"为无弹幕
    std::string Texture = "DefaultTexture";
};
//---Turrent---//
class Turrent final
{
    friend class ::Game;
    friend class TurFactory;

private:

    int flag = -1;

    inline void Initial()
    {
        active = true;
        ActiveCounter = 0;
        animation = true;
        AnimationTimeCounter = 0;
        AnimationFrameCounter = 0;
        attack = false;
        AttackCdCounter = 0;
        MaxAttackCd = 60;

        width = 100;
        height = 100;

        damage = 30;

        old_rotation = 0.0f;
        direction = old_direction = 1;
    }

public:

    TurType* type;

    bool active = false;
    bool animation = false;
    bool attack = false;
    frame ActiveCounter = 0;
    frame AnimationTimeCounter = 0;
    frame AnimationFrameCounter = 0;
    frame AttackCdCounter = 0;
    frame MaxAttackCd = 60;

    float width = 16;
    float height = 16;

    int damage = 5;

    float px = -1;
    float py = -1;

    float rotation = 0.0f;
    float old_rotation = 0.0f;
    int direction = 1;
    int old_direction = -1;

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
//---ModTurrent---//
class ModTurrent
{
    friend class ::Game;
    friend class TurFactory;
public:
    //for class ITurrent<T>
    virtual void placementClone(ModTurrent* &) = 0;
    virtual void newClone(ModTurrent* &) = 0;
protected:
    //for class CustomizeTurrent

    virtual void Kill(Turrent& self);
    virtual void StopAnimation(Turrent& self);
    virtual void PlayAnimation(Turrent& self);

public:

    virtual ~ModTurrent() = default;
    virtual void SetDefaults(Turrent& self);
    virtual void SetStaticDefaults(TurType* type);
    virtual void AI(Turrent& self);
    virtual void Draw(Turrent& self, QPainter& painter);
    virtual void StaticDraw(Turrent& self, QPainter& painter) const;
    virtual bool Attack(Turrent& self, const QRectF& Collision);
    virtual void Shoot(Turrent& self, const QPointF& TargetPos);

};
//--TurFactory---//
class TurFactory
{
    friend class ::Game;
    friend class TurType;
    friend class ::TurBar;
    template<typename T> friend class ITurrent;

private:
    struct TypeInfoWithInstance
    {
        TurType TypeInfo;
        ModTurrent* Instance = nullptr;
    };
    struct TypesQueen
    {
    public:

        std::vector<TypeInfoWithInstance> Types;
        std::map<std::string, int> Name;

    public:

        TypeInfoWithInstance& operator[](int index)
        {
            return Types[index];
        }
        TypeInfoWithInstance& operator[](const std::string& name)
        {
            return Types[Name[name]];
        }

        TurType* insert(ModTurrent* modTurrent)
        {
            Types.push_back({{}, modTurrent});
            TurType& type = Types.back().TypeInfo;
            modTurrent->SetStaticDefaults(&type);
            type.ID = Name.size();

            auto it = Name.find(type.Name);
            if(it != Name.end())
            {
                Types.pop_back();
                return nullptr;
            }

            Name.insert({type.Name, type.ID});

            std::string t_path = ":/test/image/";
            t_path += type.Texture;
            TurFactory::TurResources.insert(
                {type.Texture, QImage(t_path.c_str())});

            return &type;
        }

        inline int size()
        {
            if(Types.size() != Name.size())
            {
                throw "Error: t_1; detail: 炮塔ID注册未对齐！";
            }
            return Types.size();
        }
    };

    inline static std::vector<Turrent> TurrentPool;
    inline static std::vector<ModTurrent*> ModTurrentPool;
    inline static TypesQueen TurrentTypes;
    inline static std::map<std::string, QImage> TurResources;

    inline static ModTurrent* getInstance(int id)
    {
        return TurrentTypes[id].Instance;
    }
    inline static ModTurrent* getInstance(const std::string& name)
    {
        return TurrentTypes[name].Instance;
    }
    inline static ModTurrent* getInstance(const TurType& type)
    {
        return TurrentTypes[type.ID].Instance;
    }
    template<typename T>
    inline static ModTurrent* getInstance()
    {
        return TurrentTypes[TypeInfo<T>().ID].Instance;
    }

    inline static int FindFreeSpace()
    {
        int old = 0;
        for (int i = 0; i < TurrentPool.size(); i++)
        {
            if(!TurrentPool[i].active) { return i; }
            if(TurrentPool[old].ActiveCounter < TurrentPool[i].ActiveCounter)
            {
                old = i;
            }
        }
        return old;
    }

public:
    template<typename T>
    static TurType& TypeInfo()
    {
        return ITurrent<T>::typeInfo;
    }

    //辅助函数
    inline static QImage& getImage(const std::string& texture)
    {
        return TurResources[texture];
    }

    inline static TurType& getType(int id)
    {
        return TurrentTypes[id].TypeInfo;
    }
    inline static TurType& getType(const std::string& name)
    {
        return TurrentTypes[name].TypeInfo;
    }
    template<typename T>
    inline static TurType& getType()
    {
        return TurrentTypes[TypeInfo<T>().ID].TypeInfo;
    }

    //主功能
    static void Initital();
    static void Clear();
    static void PreUpdate();
    static void Update();
    static void Draw(QPainter& painter);

    //---NewProjectile---//
    static void NewTurrent(
        TurType& type,
        int px, int py,
        float rotation,
        float ai0 = 0.0f, float ai1 = 0.0f, float ai2 = 0.0f);

    inline static void NewTurrent(
        int id,
        int px, int py,
        float rotation,
        float ai0 = 0.0f, float ai1 = 0.0f, float ai2 = 0.0f)
    {
        TurType& type = getType(id);
        NewTurrent(type, px, py, rotation, ai0, ai1, ai2);
    }

    inline static void NewTurrent(
        const std::string& name,
        int px, int py,
        float rotation,
        float ai0 = 0.0f, float ai1 = 0.0f, float ai2 = 0.0f)
    {
        TurType& type = getType(name);
        NewTurrent(type, px, py, rotation, ai0, ai1, ai2);
    }

    template <typename T>
    inline static void NewTurrent(
        int px, int py,
        float rotation,
        float ai0 = 0.0f, float ai1 = 0.0f, float ai2 = 0.0f)
    {
        TurType& type = getType<T>();
        NewTurrent(type, px, py, rotation, ai0, ai1, ai2);
    }
};
//---ITurrent---//
template<typename T>
class ITurrent: public ModTurrent
{
    friend class TurFactory;
private:
    void placementClone(ModTurrent* & ptr) override{ new (ptr) T(); }
    void newClone(ModTurrent* & ptr) override{ ptr = new T(); }
    inline static TurType* Regist()
    {
        static bool registed = false;
        if(registed) { throw "Error: pro_0; detail: 弹幕ID重注册"; }

        ModTurrent* instance = new T();
        TurType* res = TurFactory::TurrentTypes.insert(instance);
        if(nullptr == res) { throw "Error: pro_2; detail: 弹幕ID重注册"; }

        res->isSingle = sizeof(T) == sizeof(ITurrent<T>);
        return res;
    }
public:
    inline ITurrent() { typeInfo; }
    virtual ~ITurrent() = default;
    static TurType* typeInfo;
};
template <typename T>
TurType* ITurrent<T>::typeInfo = Regist();

}

#endif // TURRENT_H
