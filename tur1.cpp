#include "tur1.h"

void Tur1::SetDefaults(Turrent& self)
{
    self.width = self.height = 150;

    self.damage = 400;
    self.MaxAttackCd = 60;
}
void Tur1::SetStaticDefaults(TurType* type)
{
    type->ShowFramePerAnimationFrame = 10;
    type->MaxAnimation = 3;
    type->Name = "Tur1";
    type->ProName = "Rocket";
    type->Texture = "Tur1";
    type->price = 30;
}

