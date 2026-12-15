#ifndef PRO2_H
#define PRO2_H

#include "projectile.h"
using namespace AppProjectile;

class Rocket: public IProjectile<Rocket>
{
public:
    ~Rocket() override = default;
    void SetDefaults(Projectile& self) override;
    void SetStaticDefaults(ProType* type) override;
    bool isHit(Projectile& self, const QRectF& Collision) override;
    void AI(Projectile& self) override;
};

#endif // PRO2_H
