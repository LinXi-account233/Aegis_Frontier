#ifndef TUR1_H
#define TUR1_H

#include "turrent.h"
using namespace AppTurrent;

class Tur1: public ITurrent<Tur1>
{
public:
    ~Tur1() override = default;
    void SetDefaults(Turrent& self) override;
    void SetStaticDefaults(TurType* type) override;
};


#endif // TUR1_H
