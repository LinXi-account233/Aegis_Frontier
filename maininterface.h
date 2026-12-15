#ifndef MAININTERFACE_H
#define MAININTERFACE_H

#include "_framework.h"
#include "mainwindow.h"

class MainMenuInterface: public Scene
{
private:

    QImage mainmenu = QImage(":/test/image/mainmenu");
    QImage helpmenu = QImage(":/test/image/HelpInterface");

    int flag = 0;

public:
    MainMenuInterface() = default;
    ~MainMenuInterface() override = default;

    void FrameExcute(QPainter& painter) override;
    void ProcessMouse(QPoint pos) override;
    void Initial() override;
};

#endif // MAININTERFACE_H
