#include "tur2.h"

void tur2::SetDefaults(Turrent& self)
{
    self.width = self.height = 150;

    self.damage = 200;
    self.MaxAttackCd = 20;
}
void tur2::SetStaticDefaults(TurType* type)
{
    type->MaxAnimation = 3;
    type->ShowFramePerAnimationFrame = 5;
    type->Name = "Tur2";
    type->Texture = "Tur2";
    type->ProName = "Pro1";
    type->price = 10;
}
