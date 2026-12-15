#include "turrent.h"
#include "projectile.h"

using namespace AppTurrent;

void ModTurrent::Kill(Turrent& self)
{
    self.active = false;
    self.attack = false;
    self.animation = false;
}

void ModTurrent::StopAnimation(Turrent& self)
{
    self.animation = false;
}

void ModTurrent::PlayAnimation(Turrent& self)
{
    self.animation = true;
}

void ModTurrent::SetDefaults(Turrent& self)
{
    self.width = 16;
    self.height = 16;
    self.damage = 20;
}
void ModTurrent::SetStaticDefaults(TurType* type)
{
    type->MaxAnimation = 1;
    type->ShowFramePerAnimationFrame = 60;
}
void ModTurrent::AI(Turrent& self)
{
    if(!self.active) return;

    if(self.attack)
    {
        self.AttackCdCounter++;
        if(self.AttackCdCounter >= self.MaxAttackCd)
        {
            self.AttackCdCounter = 0;
            self.attack = false;
        }
    }

    self.ActiveCounter++;

    //绘制逻辑更新

    if(self.attack)
    {
        if(self.AnimationFrameCounter < 1)
        {
            return;
        }
        self.AnimationTimeCounter++;
        if(0 == self.AnimationTimeCounter % self.type->ShowFramePerAnimationFrame)
        {
            self.AnimationFrameCounter++;
            if(self.type->MaxAnimation == self.AnimationFrameCounter)
            {
                self.AnimationTimeCounter = 0;
                self.AnimationFrameCounter = 0;
            }
        }
    }
    else
    {
        self.AnimationFrameCounter = 0;
    }
}
void ModTurrent::Draw(Turrent& self, QPainter& painter)
{
    const QImage& CompleteImage = TurFactory::getImage(self.type->Texture);

    QRect source{
        QPoint{0,  CompleteImage.height() / self.type->MaxAnimation * self.AnimationFrameCounter},
        QSize{CompleteImage.width(), CompleteImage.height() / self.type->MaxAnimation}
    };



    painter.save();
    {
        painter.translate(self.Center());

        painter.rotate(self.rotation * 57.3f - 90);
        painter.scale(self.height / source.height() , self.height / source.height());
        painter.translate(-source.width() / 2.0f, -source.height() / 2.0f);

        painter.drawImage(
            0, 0,
            CompleteImage,
            source.x(), source.y(),
            source.width(), source.height());
    }
    painter.restore();

}
void ModTurrent::StaticDraw(Turrent& self, QPainter& painter) const
{
    const QImage& CompleteImage = TurFactory::getImage(self.type->Texture);

    QRect source{
        QPoint{0, 0},
        QSize{CompleteImage.width(), CompleteImage.height() / self.type->MaxAnimation}
    };



    painter.save();
    {
        painter.translate(self.LeftTop());

        painter.setBrush(Qt::white);
        painter.drawRoundedRect(QRectF{0, 0, self.width, self.height}, 15.0f, 15.0f);
        painter.scale(self.height / source.height() , self.height / source.height());

        painter.drawImage(
            (source.height() - source.width()) / 2, 0,
            CompleteImage,
            source.x(), source.y(),
            source.width(), source.height());
    }
    painter.restore();
}
bool ModTurrent::Attack(Turrent& self, const QRectF& Collision)
{
    if(self.AttackCdCounter != 0) return false;

    constexpr float DetectionRadius = 360;
    float dx = std::clamp(self.Center().x(), Collision.left(), Collision.right()) - self.Center().x();
    float dy = std::clamp(self.Center().y(), Collision.top(), Collision.bottom()) - self.Center().y();
    if(std::pow(dx, 2) + std::pow(dy, 2) <= std::pow(DetectionRadius, 2))
    {
        self.rotation = std::atan2(dy, dx);
        self.attack = true;
        return true;
    }
    return false;
}
void ModTurrent::Shoot(Turrent& self, const QPointF& TargetPos)
{
    AppProjectile::ProFactory::NewProjectile(
        self.type->ProName,
        self.Center().x(), self.Center().y(),
        15.0f,
        self.rotation,
        self.damage);

    self.AnimationFrameCounter = 1;
    self.AttackCdCounter = 0;
}
//---TurFactory---//
void TurFactory::Initital()
{
    const int POOLLENGTH = 196;
    TurrentPool.resize(POOLLENGTH, {});
    ModTurrentPool.resize(POOLLENGTH, nullptr);
}
void TurFactory::Clear()
{
    TurrentPool.clear();
    for(auto& ptr: ModTurrentPool)
    {
        delete ptr;
    }
    ModTurrentPool.clear();
}
void TurFactory::PreUpdate()
{
    for(auto& tur: TurrentPool)
    {
        if(tur.active || tur.flag == -1) continue;

        delete ModTurrentPool[tur.flag];
        ModTurrentPool[tur.flag] = nullptr;
    }
}
void TurFactory::Update()
{
    for(auto& tur: TurrentPool)
    {
        if(!tur.active) continue;
        ModTurrent* modTur;
        if(tur.type->isSingle)
        { modTur = getInstance(*tur.type); }
        else
        { modTur = ModTurrentPool[tur.flag]; }

        modTur->AI(tur);
    }
}
void TurFactory::Draw(QPainter& painter)
{
    for(auto& tur: TurrentPool)
    {
        if(!tur.active) continue;
        ModTurrent* modTur;
        if(tur.type->isSingle)
        { modTur = getInstance(*tur.type); }
        else
        { modTur = ModTurrentPool[tur.flag]; }

        modTur->Draw(tur, painter);
    }
}
void TurFactory::NewTurrent(
    TurType& type,
    int px, int py,
    float rotation,
    float ai0, float ai1, float ai2)
{
    Turrent& old_turrent = TurrentPool[FindFreeSpace()];
    ModTurrent* modTurrent;

    //清理资源
    do{
        if(old_turrent.flag == -1)
        {
            if(type.isSingle)
            {
                modTurrent = getInstance(type);
                break;
            }

            auto it = find(
                ModTurrentPool.begin(),
                ModTurrentPool.end(),
                nullptr);
            if(it == ModTurrentPool.end())
            {
                old_turrent.active = false;
                old_turrent.animation = false;
                old_turrent.attack = false;
                throw "Error: t_4; detail: Mod炮塔池已满";
                return;
            }
            old_turrent.flag = distance(
                ModTurrentPool.begin(), it);
            modTurrent = *it;
            break;
        }


        if(type.isSingle)
        {
            delete ModTurrentPool[old_turrent.flag];
            modTurrent = getInstance(type);
            break;
        }

        if(old_turrent.type->ID == type.ID)
        {
            ModTurrentPool[old_turrent.flag]->~ModTurrent();
            getInstance(type)->
                placementClone(ModTurrentPool[old_turrent.flag]);
        }
        else
        {
            delete ModTurrentPool[old_turrent.flag];
            getInstance(type)->
                newClone(ModTurrentPool[old_turrent.flag]);
        }

        modTurrent = ModTurrentPool[old_turrent.flag];
    }while(0);


    //初始化
    Turrent& turrent = old_turrent;

    turrent.Initial();
    modTurrent->SetDefaults(turrent);
    //个性化配置
    turrent.type = &getType(type.ID);
    turrent.px = px - turrent.width / 2;
    turrent.py = py + turrent.height / 2;
    turrent.rotation = rotation;
    turrent.ai[0] = ai0;
    turrent.ai[1] = ai1;
    turrent.ai[2] = ai2;
}



