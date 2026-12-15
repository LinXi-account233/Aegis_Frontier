#ifndef TUR2_H
#define TUR2_H

#include "turrent.h"
using namespace AppTurrent;

class tur2: public ITurrent<tur2>
{
public:
    ~tur2() = default;
    void SetDefaults(Turrent& self) override;
    void SetStaticDefaults(TurType* type) override;
};

#endif // TUR2_H
