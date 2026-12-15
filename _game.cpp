#include "monster.h"
#include "monster1.h"

#include "projectile.h"
#include "turrent.h"

#include "_game.h"

void Game::FrameExcute(QPainter& painter)
{
    p = &painter;
    switch(state)
    {
    case GameState::prepare:
    {
        Prepare();
        break;
    }
    case GameState::pause:
    {
        Pause();

        p->save();
        {
            QBrush brush{QColor(96, 96, 128, 192), Qt::SolidPattern};
            p->setBrush(brush);
            p->drawRect(0, 0, 1920, 80);
        }
        p->restore();

        p->save();
        {
            p->setBrush(Qt::white);
            p->drawRoundedRect(QRect{0, 0, 300, 60}, 10, 10);
            p->drawRoundedRect(QRect{300, 0, 300, 60}, 10, 10);
        }
        p->restore();
        p->save();
        {
            QString buffer = "Coin: ";
            buffer += QString::number(Coin);
            QFont font;
            font.setPointSize(16);
            font.setBold(true);
            p->setFont(font);

            p->drawText(QPoint(0, 40), buffer);

            buffer = "LevelHp: " + QString::number(LevelHp);
            p->drawText(QPoint(300, 40), buffer);
        }
        p->restore();

        p->save();
        {
            p->drawImage(QRect{1600, 0, 80, 80}, PauseButton, QRect{0, 145, 143, 145});
        }
        p->restore();

        break;
    }
    case GameState::run1:
    {
        Run1();

        p->save();
        {
            for(auto& row: Map)
            {
                for(auto& block: row)
                {
                    p->drawRoundedRect(QRect{block.LeftTop(), block.Size()}, 10, 10);
                }
            }
        }
        p->restore();

        if(turBar.visible)
        {
            const QPoint blockpos = PositionToBlock(QPoint{turBar.x, turBar.y});
            const Block block = getBlock(blockpos.x(), blockpos.y());

            p->save();
            {
                QBrush brush(Qt::SolidPattern);
                if(!block.isOccupied)    brush.setColor(QColor(128, 128, 128, 128));
                else    brush.setColor(QColor(128, 0, 0, 128));
                p->setBrush(brush);
                p->drawRoundedRect(QRect{block.LeftTop(),block.RightBottom()}, 15.0f, 15.0f);
            }
            p->restore();
            turBar.Draw(*p);
        }
        else
        {

        }

        p->save();
        {
            QBrush brush{QColor(96, 96, 128, 192), Qt::SolidPattern};
            p->setBrush(brush);
            p->drawRect(0, 0, 1920, 80);
        }
        p->restore();

        p->save();
        {
            p->setBrush(Qt::white);
            p->drawRoundedRect(QRect{0, 0, 300, 60}, 10, 10);
            p->drawRoundedRect(QRect{300, 0, 300, 60}, 10, 10);
        }
        p->restore();
        p->save();
        {
            QString buffer = "Coin: ";
            buffer += QString::number(Coin);
            QFont font;
            font.setPointSize(16);
            font.setBold(true);
            p->setFont(font);

            p->drawText(QPoint(0, 40), buffer);

            buffer = "LevelHp: " + QString::number(LevelHp);
            p->drawText(QPoint(300, 40), buffer);
        }
        p->restore();

        p->save();
        {
            p->drawImage(QRect{1600, 0, 80, 80}, PauseButton, QRect{0, 0, 143, 145});
        }
        p->restore();

        break;
    }
    case GameState::run2:
    {
        Run2();
        break;
    }
    case GameState::preview:
    {
        Preview();
        break;
    }
    case GameState::lose:
    {
        Lose();
        break;
    }
    case GameState::win:
    {
        Win();
        break;
    }
    }




    p = nullptr;
    TimeCounter++;
}

void Game::ProcessMouse(QPoint pos)
{
    switch(state)
    {
    case Game::GameState::run2:
    case Game::GameState::run1:
    {
        QRect PauseRect{1600, 0, 80, 80};
        if(PauseRect.contains(pos))
        {
            state = GameState::pause;
            break;
        }

        if(turBar.visible && !turBar.flag)
        {
            QRect BarRect{turBar.x, turBar.y, turBar.width, -turBar.height};
            BarRect = BarRect.normalized();

            if(BarRect.contains(pos))
            {
                int id = turBar.GetTurID(pos);
                QPoint blockpos = PositionToBlock(QPoint{turBar.x, turBar.y});
                AppTurrent::TurType& type = AppTurrent::TurFactory::getType(id);
                if(type.price <= Coin && !getBlock(blockpos.x(), blockpos.y()).isOccupied)
                {
                    SetBlockState(blockpos.x(), blockpos.y(), true);
                    Coin -= type.price;
                    AppTurrent::TurFactory::NewTurrent(id, turBar.x, turBar.y, 0.0f);
                }
            }
            turBar.flag = false;
            turBar.visible = false;
        }
        else if(turBar.visible && turBar.flag)
        {
            if(turBar.isDelete(pos))
            {
                const QPoint block = PositionToBlock(QPoint{turBar.x, turBar.y});

                for(auto& tur: AppTurrent::TurFactory::TurrentPool)
                {
                    if(!tur.active) continue;
                    if(PositionToBlock(tur.Center()) == block)
                    {
                        tur.active = false;
                        Coin += tur.type->price / 2;
                        SetBlockState(block.x(), block.y(), false);
                        break;
                    }
                }
            }
            turBar.flag = false;
            turBar.visible = false;
        }
        else if(getBlock(PositionToBlock(pos).x(), PositionToBlock(pos).y()).isLegal)
        {
            turBar.flag = getBlock(PositionToBlock(pos).x(), PositionToBlock(pos).y()).isOccupied;
            turBar.visible = true;
            pos = BlockToPosition(PositionToBlock(pos)).toPoint();
            turBar.x = pos.x();
            turBar.y = pos.y();
        }
        break;
    }
    case Game::GameState::lose:
    {
        QRect RestartButton{740, 570, 430, 150};
        QRect ExitButton{740, 770, 430, 150};

        if(false);
        else if(RestartButton.contains(pos))
        {
            Clear();
            LoadLevel();
        }
        else if(ExitButton.contains(pos))
        {
            Clear();
            MainWindow::ChangeSence(0);
        }
        else;

        break;
    }
    case Game::GameState::pause:
    {
        QRect PauseRect{1600, 0, 80, 80};
        QRect ContinueButton{700, 180, 520, 200};
        QRect RestartButton{700, 430, 520, 200};
        QRect ExitButton{700, 670, 520, 200};

        if(false);
        else if(ContinueButton.contains(pos) || PauseRect.contains(pos))
        {
            state = GameState::run1;
        }
        else if(RestartButton.contains(pos))
        {
            Clear();
            LoadLevel();
        }
        else if(ExitButton.contains(pos))
        {
            Clear();
            MainWindow::ChangeSence(0);
        }
        else;

        break;
    }
    case Game::GameState::win:
    {
        //qDebug() << pos;
        QRect NextButton{740, 560, 440, 150};
        QRect ExitButton{740, 770, 440, 150};

        if(false) {}
        else if(NextButton.contains(pos))
        {
            Clear();
            LevelFactory::SetCurrentLevel();
            LoadLevel();
        }
        else if(ExitButton.contains(pos))
        {
            Clear();
            MainWindow::ChangeSence(0);
        }
        else{}

        break;
    }
    default:
    {

    }
    }
}

void Game::Initial()
{
    //TODO:
    LoadLevel();

    WinMenu.load(":/test/image/win.png");
    LoseMenu.load(":/test/image/lose.png");
    StopMenu.load(":/test/image/stop.png");
}
void Game::Clear()
{
    state = GameState::run1;
    Coin = 0;
    LevelHp = 0;
    Map.clear();
    waveCounter = 0;
    TimeCounter = 0;
    turBar = TurBar();
    MonFactory::Clear();
    AppProjectile::ProFactory::Clear();
    AppTurrent::TurFactory::Clear();
}

void Game::Prepare(){}
void Game::Pause()
{
    p->drawImage(QRect{0, 0, 1920, 1080}, LevelFactory::GetImage(BackGround()));
    MonFactory::Draw(*p);
    AppProjectile::ProFactory::Draw(*p);
    AppTurrent::TurFactory::Draw(*p);
    p->drawImage(QRect{0, 0, 1920, 1080}, StopMenu);
    //Debug
    // {
    //     p->drawRect(700, 180, 520, 200);
    //     p->drawRect(700, 430, 520, 200);
    //     p->drawRect(700, 670, 520, 200);
    // }
}

void Game::Run1()
{
    //TODO: 背景管理
    const QImage& image = LevelFactory::GetImage(BackGround());

    p->drawImage(QRect{0, 0, 1920, 1080}, image);

    // if(TimeCounter%60 == 0)
    // {
    //     const std::vector<QPoint>& pathPoints = level->paths[0];

    //     MonFactory::NewMonster(
    //         MonCode1::typeInfo,
    //         BlockToPosition(SpawnBlockPos()).x(),
    //         BlockToPosition(SpawnBlockPos()).y(),
    //         pathPoints
    //         );
    // }

    do{
        if(this->waveCounter >= level->waves.size())
        {
            break;
        }
        if(this->TimeCounter >= this->Wave().duration)
        {
            this->waveCounter++;
            this->TimeCounter = 0;

            if(waveCounter >= level->waves.size())  break;
        }

        const Level::Path& path = level->paths.front();
        for(auto& info: this->Wave().spawnQueen)
        {
            if(this->TimeCounter == info.spawnTime)
            {
                MonFactory::NewMonster(
                    MonCode1::typeInfo,
                    BlockToPosition(SpawnBlockPos()).x(),
                    BlockToPosition(SpawnBlockPos()).y(),
                    path);
            }
        }
    }while(false);

    // if(TimeCounter == 0)
    // {
    //     AppProjectile::ProFactory::NewProjectile(
    //         "Pro1",
    //         960, 540,
    //         5.0f, rand()%6280 / 1000.0f
    //         );
    // }

    {
        MonFactory::PreUpDate();


        MonFactory::UpDate();
    }

    {
        using namespace AppProjectile;
        for(auto& pro: ProFactory::ProjectilePool)
        {
            if(!pro.active||!pro.animation) { continue; }
            ModProjectile* modPro;

            if(pro.type->isSingle)
            { modPro = ProFactory::getInstance(*pro.type); }
            else
            { modPro = ProFactory::ModProjectilePool[pro.flag]; }

            for(auto& mon: MonFactory::MonsterPool)
            {
                if(!mon.active) { continue; }

                if(!modPro->isHit(pro, {mon.LeftTop(),mon.Size()})) { continue; }

                ModMonster* modMon;
                if(mon.type.isSingle) { modMon = MonFactory::ModMonsterID[mon.type.ID];}
                else { modMon = MonFactory::ModMonsterPool[mon.flag]; }

                modMon->OnHit(mon, pro.damage);

                if(!pro.active) break;
            }

        }

        ProFactory::PreUpdate();
        ProFactory::Update();
    }

    {
        using namespace AppTurrent;
        for(auto& tur: TurFactory::TurrentPool)
        {
            if(!tur.active) continue;

            ModTurrent* modTur;

            if(tur.type->isSingle)
            { modTur = TurFactory::getInstance(*tur.type); }
            else
            { modTur = TurFactory::ModTurrentPool[tur.flag]; }

            if(tur.attack) continue;

            for(auto& mon: MonFactory::MonsterPool)
            {
                if(!mon.active) { continue; }
                if(!modTur->Attack(tur, {mon.LeftTop(), mon.Size()})) continue;

                modTur->Shoot(tur, mon.Center());
                break;
            }
        }

        TurFactory::PreUpdate();
        TurFactory::Update();
    }



    MonFactory::Draw(*p);
    AppTurrent::TurFactory::Draw(*p);
    AppProjectile::ProFactory::Draw(*p);



    // {
    //     int cnt = 0;
    //     for(auto& enetity: ProFactory::ProjectilePool)
    //     {
    //         if(enetity.active)
    //         {
    //             cnt++;
    //         }
    //     }
    //     qDebug() << cnt;
    // }

    if(MonFactory::noAliveMonster() && this->waveCounter == level->waves.size())
    {
        TimeCounter = 0;
        state = GameState::win;
    }


    this->TimeCounter++;
}



void Game::Run2(){}
void Game::Preview(){}
void Game::Lose()
{
    p->drawImage(QRect{0, 0, 1920, 1080}, LoseMenu);
}
void Game::Win()
{
    if(TimeCounter <= 40)
    {
        p->drawImage(QRect{0, 0, 1920, 1080}, LevelFactory::GetImage(BackGround()));
        MonFactory::Draw(*p);
        AppProjectile::ProFactory::Draw(*p);
        AppTurrent::TurFactory::Draw(*p);
    }
    else
    {
        p->drawImage(QRect{0, 0, 1920, 1080}, WinMenu);
    }
}



void Game::LoadLevel()
{
    level = &LevelFactory::GetCurrentLevel();
    {
        state = GameState::run1;
        Coin = level->initialGold;
        LevelHp = level->levelHp;
        //BackGround = level.levelName;//TODO

        //SpawnBlockPos = level.SpwanPos;
        //EndBlockPos = level.EndPos;
        //CoordinateSystemSize = {1920, 1080};//不变
        //MapSize = level.size;
        //BlockSize = {40, 40};
        MapRect = level->rect;

        Map.resize(MapSize().height());

        for(int i = 0; i < MapSize().height(); i++)
        {
            Map[i].resize(MapSize().width());
            for(int j = 0; j < MapSize().width(); j++)
            {
                Map[i][j] = {MapRect.x() + j * BlockSize().width(), MapRect.y() + i * BlockSize().height(),
                             BlockSize().width(), BlockSize().height()};
            }
        }

        for(const auto& path: level->paths)
        {
            for(int k = 0; k < path.size() - 1; k++)
            {
                const QPoint& pA = path[k];
                const QPoint& pB = path[k + 1];
                for(int i = std::max(0, std::min(pA.x(), pB.x()) ); i <= std::min(MapSize().width() - 1, std::max(pA.x(), pB.x())); i++)
                {
                    for(int j = std::max(0, std::min(pA.y(), pB.y())); j <= std::min(MapSize().height() - 1, std::max(pA.y(), pB.y())); j++)
                    {
                        Map[j][i].isLegal = false;
                    }
                }
            }
        }

        //totalWave = level.waves.size();
        waveCounter = 0;
        TimeCounter = 0;

        MonFactory::Initial();
        AppProjectile::ProFactory::Initital();
        AppTurrent::TurFactory::Initital();
    }
}


