#include "pro2.h"

void Rocket::SetDefaults(Projectile& self)
{
    self.width = 32;
    self.height = 115;

    self.damage = 30;
    self.speed = 0.05;
}

void Rocket::SetStaticDefaults(ProType* type)
{
    type->ShowFramePerAnimationFrame = 60;
    type->MaxAnimation = 1;
    type->Name = "Rocket";
    type->Texture = "rocket";
}

bool Rocket::isHit(Projectile& self, const QRectF& Collision)
{
    if(self.ai[1] != 0 && self.ai[1] != 15) return false;

    QRectF s_CollisionBox{
        self.LeftTop(),
        self.Size()
    };

    if(s_CollisionBox.intersects(Collision))
    {
        self.ai[1] = 15;
        return true;
    }
    return false;
}

void Rocket::AI(Projectile& self)
{
    IProjectile<Rocket>::AI(self);

    if(self.ai[1] != 0)
    {
        self.ai[1]--;
    }
}
