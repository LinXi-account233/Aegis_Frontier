#ifndef PRO3_H
#define PRO3_H

#include "projectile.h"
using namespace AppProjectile;

class Pro3: public IProjectile<Pro3>
{
public:
    ~Pro3() override = default;
    void SetDefaults(Projectile& self) override;
    void SetStaticDefaults(ProType* type) override;
    bool isHit(Projectile& self, const QRectF& Collision) override;
    void AI(Projectile& self) override;
};

#endif // PRO3_H
