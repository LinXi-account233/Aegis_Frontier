#include "tur3.h"
#include "projectile.h"

void tur3::SetDefaults(Turrent& self)
{
    self.width = self.height = 150;

    self.damage = 50;
    self.MaxAttackCd = 120;
}
void tur3::SetStaticDefaults(TurType* type)
{
    type->MaxAnimation = 3;
    type->ShowFramePerAnimationFrame = 10;
    type->Name = "Tur3";
    type->Texture = "Tur3";
    type->ProName = "Pro3";
    type->price = 50;
}
void tur3::Shoot(Turrent& self, const QPointF& TargetPos)
{

    AppProjectile::ProFactory::NewProjectile(
        self.type->ProName,
        TargetPos.x(), TargetPos.y(),
        0.0f,
        self.rotation,
        self.damage);

    self.AnimationFrameCounter = 1;
    self.AttackCdCounter = 0;
}


