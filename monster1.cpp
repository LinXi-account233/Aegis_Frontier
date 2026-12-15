#include "monster1.h"

void MonCode1::SetDefaults(Monster& self)
{
    self.width = 76;
    self.height = 92;

    self.speed = 2;
    self.maxHp = 3000;
    self.hp = 3000;
}


void MonCode1::SetStaticDefaults(MonType& type)
{
    type.Texture = ":/test/image/NPC_3";
    type.MaxAnimation = 3;
    type.AnimationFramePerLogicFrame = 20;
    type.Value = 10;
}


