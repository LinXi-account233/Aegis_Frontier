#ifndef LEVELCHOOSEINTERFACE_H
#define LEVELCHOOSEINTERFACE_H

#include "mainwindow.h"
#include "level.h"
class LevelChooseInterface: public Scene
{
private:

    QImage background = QImage(":/test/image/LevelInterface.png");

public:
    LevelChooseInterface();
    ~LevelChooseInterface() override = default;

    virtual void FrameExcute(QPainter& painter) override;
    virtual void ProcessMouse(QPoint pos) override;
    virtual void Initial() override;
};

#endif // LEVELCHOOSEINTERFACE_H
