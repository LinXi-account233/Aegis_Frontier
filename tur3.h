#ifndef TUR3_H
#define TUR3_H

#include "turrent.h"
using namespace AppTurrent;

class tur3: public ITurrent<tur3>
{
public:
    ~tur3() = default;
    void SetDefaults(Turrent& self) override;
    void SetStaticDefaults(TurType* type) override;
    void Shoot(Turrent& self, const QPointF& TargetPos) override;
};

#endif // TUR3_H
