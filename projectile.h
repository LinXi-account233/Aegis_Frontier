#ifndef PROJECTILE_H
#define PROJECTILE_H

#include "_framework.h"


class Game;
namespace AppProjectile
{
template<typename T> class IProjectile;
//---ProType---//
struct ProType
{
    friend class ::Game;
    friend class ProFactory;
    template<typename T> friend class IProjectile;
private:

    bool isSingle = true;

public:

    int ID = -1;
    frame MaxAnimation = 1;
    frame ShowFramePerAnimationFrame = 60;
    std::string Name = "Untitled";
    std::string Texture = "DefaultTexture";
};
//---Projectile---//
class Projectile final
{
    friend class ::Game;
    friend class ProFactory;

private:

    int flag = -1;

    inline void Initial()
    {
        active = true;
        ActiveCounter = 0;
        animation = true;
        AnimationTimeCounter = 0;
        AnimationFrameCounter = 0;

        width = 16;
        height = 16;

        damage = 30;

        old_px = -1;
        old_py = -1;

        old_speed = 0.0f;
        old_rotation = 0.0f;
        direction = old_direction = 1;

        old_vx = 0.0f;
        old_vy = 0.0f;
    }

public:

    ProType* type;

    bool active = false;
    bool animation = false;
    frame ActiveCounter = 0;
    frame AnimationTimeCounter = 0;
    frame AnimationFrameCounter = 0;

    float width = 16;
    float height = 16;

    int damage = 5;

    float px = -1;
    float py = -1;
    float old_px = -1;
    float old_py = -1;

    float speed = 0.0f;
    float old_speed = 0.0f;
    float rotation = 0.0f;
    float old_rotation = 0.0f;
    int direction = 1;
    int old_direction = -1;

    float vx = 0.0f;
    float vy = 0.0f;
    float old_vx = 0.0f;
    float old_vy = 0.0f;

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
//---ModProjectile---//
class ModProjectile
{
    friend class ::Game;
    friend class ProFactory;
public:
    //for class IModProjectile<T>
    virtual void placementClone(ModProjectile* &) = 0;
    virtual void newClone(ModProjectile* &) = 0;
protected:
    //for class CustomizeProjectile

    virtual void Kill(Projectile& self);

    virtual void Hind(Projectile& self);

public:

    virtual ~ModProjectile() = default;

    virtual void SetDefaults(Projectile& self);

    virtual void SetStaticDefaults(ProType* type);

    virtual void AI(Projectile& self);

    virtual void Draw(Projectile& self, QPainter& painter);

    virtual bool isHit(Projectile& self, const QRectF& Collision);

};
//---ProFactory---//
class ProFactory
{
    friend class ::Game;
    template<typename T> friend class IProjectile;

private:

    struct TypeInfoWithInstance
    {
        ProType TypeInfo;
        ModProjectile* Instance = nullptr;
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

        ProType* insert(ModProjectile* modProjectile)
        {
            // auto it = Name.find(name);
            // if(it != Name.end())
            // {
            //     return nullptr;
            // }
            // Types.push_back({{} , modProjectile});
            // Name.insert({name, Name.size()});
            // return &(Types.back().TypeInfo);
            Types.push_back({{}, modProjectile});
            ProType& type = Types.back().TypeInfo;
            modProjectile->SetStaticDefaults(&type);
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
            ProFactory::ProResources.insert(
                {type.Texture, QImage(t_path.c_str())});

            return &type;
        }

        inline int size()
        {
            if(Types.size() != Name.size())
            {
                throw "Error: p_1; detail: 弹幕ID注册未对齐！";
            }
            return Types.size();
        }
    };

    inline static std::vector<Projectile> ProjectilePool;
    inline static std::vector<ModProjectile*> ModProjectilePool;
    inline static TypesQueen ProjectileTypes;
    inline static std::map<std::string, QImage> ProResources;

    inline static ModProjectile* getInstance(int id)
    {
        return ProjectileTypes[id].Instance;
    }
    inline static ModProjectile* getInstance(const std::string& name)
    {
        return ProjectileTypes[name].Instance;
    }
    inline static ModProjectile* getInstance(const ProType& type)
    {
        return ProjectileTypes[type.ID].Instance;
    }
    template<typename T>
    inline static ModProjectile* getInstance()
    {
        return ProjectileTypes[TypeInfo<T>().ID].Instance;
    }

    inline static int FindFreeSpace()
    {
        int old = 0;
        for (int i = 0; i < ProjectilePool.size(); i++)
        {
            if(!ProjectilePool[i].active) { return i; }
            if(ProjectilePool[old].ActiveCounter < ProjectilePool[i].ActiveCounter)
            {
                old = i;
            }
        }
        return old;
    }

public:
    template<typename T>
    static ProType& TypeInfo()
    {
        return IProjectile<T>::typeInfo;
    }

    //辅助函数
    inline static QImage& getImage(const std::string& texture)
    {
        return ProResources[texture];
    }

    inline static ProType& getType(int id)
    {
        return ProjectileTypes[id].TypeInfo;
    }
    inline static ProType& getType(const std::string& name)
    {
        return ProjectileTypes[name].TypeInfo;
    }
    template<typename T>
    inline static ProType& getType()
    {
        return ProjectileTypes[TypeInfo<T>().ID].TypeInfo;
    }

    //主功能
    static void Initital();
    static void Clear();
    static void PreUpdate();
    static void Update();
    static void Draw(QPainter& painter);

    //---NewProjectile---//
    static void NewProjectile(
        ProType& type,
        float px, float py,
        float speed, float rotation,
        int damage,
        float ai0 = 0.0f, float ai1 = 0.0f, float ai2 = 0.0f);

    inline static void NewProjectile(
        int id,
        float px, float py,
        float speed, float rotation,
        int damage,
        float ai0 = 0.0f, float ai1 = 0.0f, float ai2 = 0.0f)
    {
        ProType& type = getType(id);
        NewProjectile(type, px, py, speed, rotation, damage, ai0, ai1, ai2);
    }

    inline static void NewProjectile(
        const std::string& name,
        float px, float py,
        float speed, float rotation,
        int damage,
        float ai0 = 0.0f, float ai1 = 0.0f, float ai2 = 0.0f)
    {
        ProType& type = getType(name);
        NewProjectile(type, px, py, speed, rotation, damage, ai0, ai1, ai2);
    }

    template <typename T>
    inline static void NewProjectile(
        float px, float py,
        float speed, float rotation,
        int damage,
        float ai0 = 0.0f, float ai1 = 0.0f, float ai2 = 0.0f)
    {
        ProType& type = getType<T>();
        NewProjectile(type, px, py, speed, rotation, damage, ai0, ai1, ai2);
    }

};
//---IProjectile---//
template<typename T>
class IProjectile: public ModProjectile
{
    friend ProFactory;
private:
    void placementClone(ModProjectile* & ptr) override{ new (ptr) T(); }
    void newClone(ModProjectile* & ptr) override{ ptr = new T(); }
    inline static ProType* Regist()
    {
        static bool registed = false;
        if(registed) { throw "Error: pro_0; detail: 弹幕ID重注册"; }

        ModProjectile* instance = new T();
        ProType* res = ProFactory::ProjectileTypes.insert(instance);
        if(nullptr == res) { throw "Error: pro_2; detail: 弹幕ID重注册"; }

        res->isSingle = sizeof(T) == sizeof(IProjectile<T>);
        return res;
    }
public:
    inline IProjectile() { typeInfo; }
    virtual ~IProjectile() = default;
    inline static ProType* typeInfo = Regist();
};

}
#endif // PROJECTILE_H
