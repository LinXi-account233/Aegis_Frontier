#include "maininterface.h"

void MainMenuInterface::FrameExcute(QPainter& painter)
{
    painter.save();
    {
        if(flag)
            painter.drawImage(QRect{0, 0, 1920, 1080}, helpmenu);
        else
            painter.drawImage(QRect{0, 0, 1920, 1080}, mainmenu);
    }
    painter.restore();
}
void MainMenuInterface::ProcessMouse(QPoint pos)
{
    if(flag)
    {
        QRect CloseButton{1680, 50, 130, 150};

        if(CloseButton.contains(pos)) flag = 0;
        return;
    }
    QRect StartButton{740, 470, 440, 150};
    QRect SettingButton{740, 670, 440, 150};
    QRect ExitButton{740, 870, 440, 150};

    if(false);
    else if(StartButton.contains(pos))
    {
        //QMessageBox::information(nullptr, "开始", "未完待续，敬请期待！");
        MainWindow::ChangeSence(0);
    }
    else if(SettingButton.contains(pos))
    {
        //QMessageBox::information(nullptr, "设置", "未完待续，敬请期待！");
        flag = 1;
    }
    else if(ExitButton.contains(pos))
    {
        MainWindow::flag = 1;
        //QMessageBox::information(nullptr, "退出", "未完待续，敬请期待！");
    }
    else;
}
void MainMenuInterface::Initial()
{

}
