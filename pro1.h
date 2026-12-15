#ifndef PRO1_H
#define PRO1_H

#include "projectile.h"
using namespace AppProjectile;

class Pro1: public IProjectile<Pro1>
{
public:
    ~Pro1() override = default;
    void SetDefaults(Projectile& self) override;
    void SetStaticDefaults(ProType* type) override;
};

#endif // PRO1_H
