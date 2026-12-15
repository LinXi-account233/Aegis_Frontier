#ifndef MONSTER1_H
#define MONSTER1_H

#include "monster.h"

class MonCode1: public IModMonster<MonCode1>
{
public:

    ~MonCode1() override = default;
    void SetDefaults(Monster& self) override;
    void SetStaticDefaults(MonType& type) override;


};

#endif // MONSTER1_H
