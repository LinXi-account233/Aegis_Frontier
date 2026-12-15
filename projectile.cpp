#include "projectile.h"

using namespace AppProjectile;

//---ModProjectile---//

void ModProjectile::SetDefaults(Projectile& self)
{
    self.width = 16;
    self.height = 16;

    self.damage = 5;
}

void ModProjectile::SetStaticDefaults(ProType* type)
{
    type->ShowFramePerAnimationFrame = 60;
    type->MaxAnimation = 1;
    type->Texture = "Untitled";
}

void ModProjectile::AI(Projectile& self)
{
    {
        QRectF screen{0, 0, 1920, 1080};
        if(!screen.contains({self.px, self.py}))
        {
            Kill(self);
        }
    }
    self.px += self.vx;
    self.py += self.vy;

    self.ActiveCounter++;
}

void ModProjectile::Draw(Projectile& self, QPainter& painter)
{
    const QImage& CompleteImage = ProFactory::getImage(self.type->Texture);

    QRectF target{
        {0, 0},
        self.Size()
    };
    QRect source{
        QPoint{0,  CompleteImage.height() / self.type->MaxAnimation * self.AnimationFrameCounter},
        QSize{CompleteImage.width(), CompleteImage.height() / self.type->MaxAnimation}
    };
    //QImage image = CompleteImage.copy(source);



    painter.save();
    {
        painter.translate(self.Center());

        painter.rotate(self.rotation * 57.29 + 90);
        painter.translate(-self.width / 2.0f, -self.height /2.0f);
        painter.scale(self.width / (float)source.width() , self.height / (float)source.height());
        painter.drawImage(
            0, 0,
            CompleteImage,
            source.x(), source.y(),
            source.width(), source.height());
    }
    painter.restore();



    if(self.animation)
    {
        self.AnimationTimeCounter++;
        if(0 == self.AnimationTimeCounter % self.type->ShowFramePerAnimationFrame)
        {
            self.AnimationFrameCounter++;
            self.AnimationFrameCounter %= self.type->MaxAnimation;
        }
    }
}

bool ModProjectile::isHit(Projectile& self, const QRectF& Collision)
{
    QRectF s_CollisionBox{
        self.LeftTop(),
        self.Size()
    };

    if(s_CollisionBox.intersects(Collision))
    {
        Kill(self);
        return true;
    }
    return false;
}

void ModProjectile::Kill(Projectile& self)
{
    self.active = false;
    self.animation = false;
}

void ModProjectile::Hind(Projectile& self)
{
    self.animation = false;
}

//---ProFactory---//
void ProFactory::Initital()
{
    const int POOLLENGTH = 512;
    ProjectilePool.resize(POOLLENGTH, {});
    ModProjectilePool.resize(POOLLENGTH, nullptr);
}
void ProFactory::Clear()
{
    ProjectilePool.clear();
    for(auto& ptr: ModProjectilePool)
    {
        delete ptr;
    }
    ModProjectilePool.clear();
}

void ProFactory::PreUpdate()
{
    for(auto& pro: ProjectilePool)
    {
        if(pro.active || pro.flag == -1)
        {
            continue;
        }

        delete ModProjectilePool[pro.flag];
        ModProjectilePool[pro.flag] = nullptr;
    }
}

void ProFactory::Update()
{

    for(auto& pro: ProjectilePool)
    {
        if(!pro.active) { continue; }

        if(pro.type->isSingle)
        {
            getInstance(*pro.type)->AI(pro);
            continue;
        }

        ModProjectile* modProj = ModProjectilePool[pro.flag];

        modProj->AI(pro);
    }
}

void ProFactory::Draw(QPainter& painter)
{
    for(auto& pro: ProjectilePool)
    {
        if(!pro.active || !pro.animation) { continue; }

        if(pro.type->isSingle)
        {
            getInstance(*pro.type)->Draw(pro, painter);
            continue;
        }

        ModProjectile* modProj = ModProjectilePool[pro.flag];

        modProj->Draw(pro, painter);
    }
}

void ProFactory::NewProjectile(
    ProType& type,
    float px, float py,
    float speed, float rotation,
    int damage,
    float ai0, float ai1, float ai2)
{
    Projectile& old_projectile = ProjectilePool[FindFreeSpace()];
    ModProjectile* modProjectile;

    //清理资源
    do{
        if(old_projectile.flag == -1)
        {
            if(type.isSingle)
            {
                modProjectile = getInstance(type);
                break;
            }

            auto it = find(
                ModProjectilePool.begin(),
                ModProjectilePool.end(),
                nullptr);
            if(it == ModProjectilePool.end())
            {
                old_projectile.active = false;
                old_projectile.animation = false;
                throw "Error: p_4; detail: Mod弹幕池已满";
                return;
            }
            old_projectile.flag = distance(
                ModProjectilePool.begin(),
                it);
            modProjectile = *it;
            break;
        }



        if(type.isSingle)
        {
            delete ModProjectilePool[old_projectile.flag];
            modProjectile = getInstance(type);
            break;
        }

        if(old_projectile.type->ID == type.ID)
        {
            ModProjectilePool[old_projectile.flag]->~ModProjectile();
            getInstance(type)->
                placementClone(ModProjectilePool[old_projectile.flag]);
        }
        else
        {
            delete ModProjectilePool[old_projectile.flag];
            getInstance(type)->
                newClone(ModProjectilePool[old_projectile.flag]);
        }

        modProjectile = ModProjectilePool[old_projectile.flag];

    }while(0);



    //初始化
    Projectile& projectile = old_projectile;

    projectile.Initial();
    modProjectile->SetDefaults(projectile);
    //个性化配置
    projectile.type = &getType(type.ID);
    projectile.px = px - projectile.width / 2;
    projectile.py = py + projectile.height / 2;
    projectile.speed = speed;
    projectile.rotation = rotation;
    {
        projectile.vx = speed * std::cos(static_cast<double>(rotation));
        projectile.vy = speed * std::sin(static_cast<double>(rotation));
    }
    projectile.damage = damage;
    projectile.ai[0] = ai0;
    projectile.ai[1] = ai1;
    projectile.ai[2] = ai2;
}


