#include "monster.h"
#include "_game.h"

void ModMonster::DrawSelf(Monster& self, QPainter& painter)
{
    const QImage& CompleteImage = MonFactory::GetImage(self.type.Texture);

    QRectF target{
        {0, 0},
        self.Size()
    };
    QRect source{
        QPoint{0,  CompleteImage.height() / self.type.MaxAnimation * self.AnimationCounter},
        QSize{CompleteImage.width(), CompleteImage.height() / self.type.MaxAnimation}
    };
    //QImage image = CompleteImage.copy(source);



    painter.save();
    {
        painter.translate(self.LeftTop());
        if(self.direction == 1)
        {
            painter.translate(self.width, 0);
            painter.scale(-1, 1);
        }
        painter.drawImage(target, CompleteImage, source);
    }
    painter.restore();




}



void ModMonster::DrawHealthBar(Monster& self, QPainter& painter)
{
    if(self.hp == self.maxHp) return;

    painter.save();
    {
        painter.setPen(QPen{Qt::black, 2});
        painter.setBrush(Qt::NoBrush);

        painter.drawRect(QRectF{
            self.Position(),
            QSize(self.width, 10)
        });

        painter.setPen(Qt::NoPen);
        painter.setBrush(Qt::red);

        painter.drawRect(QRectF{
            self.Position(),
            QSize(self.width * self.hp / self.maxHp, 10)
        });
    }
    painter.restore();
}



void ModMonster::Kill(Monster& self)
{
    self.active = false;
    self.show = false;
    self.animation = false;
}



void ModMonster::SetDefaults(Monster& self)
{
    self.height = 16;
    self.width = 16;

    //self.target_px = 0;
    //self.target_py = 0;
    //self.px = 0;
    //self.py = 0;
    //self.old_px = 0;
    //self.old_py = 0;

    self.speed = 5;
    //self.direction = 1;
    //self.rotation = 0;

    self.maxHp = 500;
    self.hp = 500;

    //self.pathPoints;

    //self.ai[0] = 0.0f;
    //self.ai[1] = 0.0f;
    //self.ai[2] = 0.0f;
}


void ModMonster::SetStaticDefaults(MonType& type)
{
    type.AnimationFramePerLogicFrame = 60;
    type.MaxAnimation = 1;
    type.Texture = "DefaultTexture";
    type.Value = 1000;
}



void ModMonster::AI(Monster& self)
{
    if(self.pathPoints.empty())
    {
        return;
    }

    //move
    do{
        if(self.target == -1)
        {
            self.target = 0;
        }
        if(self.target == self.pathPoints.size())
        {
            break;
        }

        const QPointF& t_pos = Game::BlockToPosition(self.pathPoints[self.target]) + QPointF{-self.Size().width() / 2.0, self.Size().height() / 2.0};

        //x
        if(t_pos.x() > self.px)
            self.px = std::min(self.px + self.speed, (float)t_pos.x());
        else
            self.px = std::max(self.px - self.speed, (float)t_pos.x());

        //y
        if(t_pos.y() > self.py)
            self.py = std::min(self.py + self.speed, (float)t_pos.y());
        else
            self.py = std::max(self.py - self.speed, (float)t_pos.y());

        if(t_pos == QPointF{self.px, self.py})
        {
            self.target++;
        }

        self.direction = (self.px <= t_pos.x())? 1 : -1;

        self.old_speed = self.speed;
        self.old_rotation = self.rotation;
        self.old_direction = self.direction;
        self.old_px = self.px;
        self.old_py = self.py;

    }while(0);


    //TODO
    //判断：是否达到终点
    //  是：扣除关卡生命值 & 消除自身
    if(Game::AchieveEnd(self.Center()))
    {
        Kill(self);
        Game::OnHurt(10);
    }

    self.ActiveCounter++;
    //绘制逻辑更新
    self.ShowCounter++;
    if(self.animation)
    {
        self.AnimationFrameCounter++;
        if(0 == self.AnimationFrameCounter % self.type.AnimationFramePerLogicFrame)
        {
            self.AnimationCounter++;
            self.AnimationCounter %= self.type.MaxAnimation;
        }
    }
}



void ModMonster::Draw(Monster& self, QPainter& painter)
{
    if(!self.show)
    {
        return;
    }



    DrawSelf(self,painter);
    DrawHealthBar(self,painter);


}



void ModMonster::Hind(Monster& self)
{
    self.show = false;
    self.animation = false;
}


void ModMonster::OnHit(Monster& self, int damage)
{
    self.hp -= damage;
    if(self.hp <= 0)
    {
        Kill(self);

        Game::AddCoin(self.type.Value);
    }
}

//---MonFactory---//

int MonFactory::FindNewSpacce()
{
    int oldest = -1;
    for(size_t i = 0; i < MonsterPool.size(); i++)
    {
        if(!MonsterPool[i].active)
            return i;
        if(oldest == -1)
        {
            oldest = i;
            continue;
        }
        if(MonsterPool[i].ActiveCounter > MonsterPool[oldest].ActiveCounter)
        {
            oldest = i;
        }
    }
    return oldest;
}

void MonFactory::Initial()
{
    const int POOLLENGTH = 256;
    MonsterPool.resize(POOLLENGTH, {});
    ModMonsterPool.resize(POOLLENGTH, nullptr);


}
void MonFactory::Clear()
{
    MonsterPool.clear();
    for(auto& ptr: ModMonsterPool)
    {
        delete ptr;
    }
    ModMonsterPool.clear();
}

void MonFactory::NewMonster(
    MonType type,
    int posX,
    int posY,
    const std::vector<QPoint>& pathPoints,
    float ai0,
    float ai1,
    float ai2)
{
    Monster& old_monster = MonsterPool[FindNewSpacce()];
    ModMonster* modMonster = nullptr;

    // if(monster.flag != -1)
    // {
    //     //清理&配置资源
    //     if(monster.type.ID == type.ID)
    //     {
    //         ModMonsterPool[monster.flag]->~ModMonster();
    //         ModMonsterID[type.ID]->
    //             placementClone(ModMonsterPool[monster.flag]);
    //     }
    //     else
    //     {
    //         delete ModMonsterPool[monster.flag];
    //         ModMonsterID[type.ID]->
    //             newClone(ModMonsterPool[monster.flag]);
    //     }

    //     modMonster = ModMonsterPool[monster.flag];
    // }
    // else
    // {
    //     //配置资源
    //     if(type.isSingle)
    //     {
    //         modMonster = ModMonsterID[type.ID];
    //     }
    //     else
    //     {
    //         auto it = std::find(ModMonsterPool.begin(), ModMonsterPool.end(), nullptr);
    //         if(it == ModMonsterPool.end())
    //         {
    //             monster.active = false;
    //             monster.show = false;
    //             monster.animation = false;
    //             return;
    //         }
    //         monster.flag = std::distance(ModMonsterPool.begin(), it);

    //         ModMonsterID[type.ID]->newClone(ModMonsterPool[monster.flag]);

    //         modMonster = ModMonsterPool[monster.flag];
    //     }
    // }

    //配置策略
    do{
        //资源清理
        if(old_monster.flag == -1)//无需清理
        {
            if(type.isSingle)//单例策略，跳过配置
            {
                modMonster = ModMonsterID[type.ID];
                break;
            }

            //动态资源
            auto it = std::find(
                ModMonsterPool.begin(),
                ModMonsterPool.end(),
                nullptr);

            if(it == ModMonsterPool.end())//动态策略池无多余空闲位
            {
                old_monster.active = false;
                old_monster.show = false;
                old_monster.animation = false;
                return;
            }

            old_monster.flag = std::distance(
                ModMonsterPool.begin(),
                it);

            modMonster = ModMonsterPool[old_monster.flag];

            break;
        }

        //需要资源清理
        if(type.isSingle)//单例策略
        {
            delete ModMonsterPool[old_monster.flag];
            modMonster = ModMonsterID[type.ID];
            break;
        }

        //动态策略
        if(old_monster.type.ID == type.ID)//同类策略
        {
            ModMonsterPool[old_monster.flag]->~ModMonster();
            ModMonsterID[type.ID]->
                placementClone(ModMonsterPool[old_monster.flag]);
        }
        else//不同类策略
        {
            delete ModMonsterPool[old_monster.flag];
            ModMonsterID[type.ID]->
                newClone(ModMonsterPool[old_monster.flag]);
        }

        modMonster = ModMonsterPool[old_monster.flag];
    }while(0);

    //初始化
    Monster& monster = old_monster;

    monster.Initial();
    modMonster->SetDefaults(monster);

    //独立配置
    monster.type = type;
    monster.px = posX - monster.width / 2;
    monster.py = posY + monster.height / 2;
    monster.pathPoints = pathPoints;
    monster.ai[0] = ai0;
    monster.ai[1] = ai1;
    monster.ai[2] = ai2;

}

void MonFactory::PreUpDate()
{
    for(auto& mon: MonsterPool)
    {
        if(mon.active)
        {
            continue;
        }

        if(mon.flag == -1)
        {
            continue;
        }

        delete ModMonsterPool[mon.flag];
        ModMonsterPool[mon.flag] = nullptr;
    }
}

void MonFactory::UpDate()
{
    for(auto& mon: MonsterPool)
    {
        if(!mon.active)
        {
            continue;
        }

        if(mon.type.isSingle)
        {
            ModMonsterID[mon.type.ID]->AI(mon);
        }
        else
        {
            ModMonsterPool[mon.flag]->AI(mon);
        }
    }

}

void MonFactory::Draw(QPainter& painter)
{
    for(auto& mon: MonsterPool)
    {
        if(!mon.active || !mon.show)
        {
            continue;
        }

        if(mon.type.isSingle)
        {
            ModMonsterID[mon.type.ID]->
                Draw(mon, painter);
        }
        else
        {
            ModMonsterPool[mon.flag]->
                Draw(mon, painter);
        }
    }
}

