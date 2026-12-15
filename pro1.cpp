#include "pro1.h"
using namespace AppProjectile;

void Pro1::SetDefaults(Projectile& self)
{
    self.width = 16;
    self.height = 16;

    self.damage = 30;
}

void Pro1::SetStaticDefaults(ProType* type)
{
    type->ShowFramePerAnimationFrame = 60;
    type->MaxAnimation = 1;
    type->Name = "Pro1";
    type->Texture = "Untitled";
}

