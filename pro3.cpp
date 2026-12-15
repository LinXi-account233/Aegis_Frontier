#include "pro3.h"
using namespace AppProjectile;

void Pro3::SetDefaults(Projectile& self)
{
    self.width = 160;
    self.height = 160;

    self.damage = 30;
    self.speed = 0.05;
}

void Pro3::SetStaticDefaults(ProType* type)
{
    type->ShowFramePerAnimationFrame = 10;
    type->MaxAnimation = 6;
    type->Name = "Pro3";
    type->Texture = "Pro3";
}

bool Pro3::isHit(Projectile& self, const QRectF& Collision)
{
    if(self.ai[1] != 0 && self.ai[1] != 5) return false;

    QRectF s_CollisionBox{
        self.LeftTop(),
        self.Size()
    };

    if(s_CollisionBox.intersects(Collision))
    {
        if(self.ai[0] == 0) self.ai[0] = 60;
        self.ai[1] = 5;
        return true;
    }
    return false;
}

void Pro3::AI(Projectile& self)
{
    IProjectile<Pro3>::AI(self);

    if(self.ai[0] != 0)
    {
        self.ai[0]--;
        if(self.ai[0] == 0)
            Kill(self);
    }
    if(self.ai[1] != 0)
    {
        self.ai[1]--;
    }
}