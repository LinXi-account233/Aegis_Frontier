#include "levelchooseinterface.h"

const int number_of_cow = 4;
const int wDistance = 100;
const int width = (1920 - 2 * 80 - (number_of_cow - 1) * wDistance) / number_of_cow;
const int hDistance = 80;
const int height = width * 1.78;

LevelChooseInterface::LevelChooseInterface()
{
    LevelFactory::Initial();
}

void LevelChooseInterface::FrameExcute(QPainter& painter)
{
    painter.drawImage(QRect{0, 0, 1920, 1080}, background);

    const std::vector<Level>& Levels = LevelFactory::levels;


    for(int i = 0; i < Levels.size(); i++)
    {
        const Level& lv = Levels[i];
        const QImage& lvImage = LevelFactory::GetImage(lv.levelName);

        QRect lvRect{80 + i * (width + wDistance), 200 + i/8 * (height + hDistance),
                      width, height};

        painter.save();
        {
            painter.drawImage(lvRect, lvImage);

            QPen pen(QColor(128, 128, 192, 255));
            pen.setWidth(10);
            painter.setPen(pen);

            painter.drawRoundedRect(lvRect, 10, 10);
        }
        painter.restore();
    }
}
void LevelChooseInterface::ProcessMouse(QPoint pos)
{
    // LevelFactory::index = 0;
    // MainWindow::ChangeSence(1);
    QRect ReturnButton{1790, 40, 100, 90};
    if(ReturnButton.contains(pos))
    {
        MainWindow::ChangeSence(2);
        return;
    }

    const std::vector<Level>& Levels = LevelFactory::levels;

    for(int i = 0; i < Levels.size(); i++)
    {
        const Level& lv = Levels[i];

        QRect lvRect{40 + i * (width + wDistance), 200 + i/8 * (height + hDistance),
                     width, height};

        if(lvRect.contains(pos))
        {
            LevelFactory::SetCurrentLevel(i);

            MainWindow::ChangeSence(1);

            return;
        }
    }

}
void LevelChooseInterface::Initial()
{

}
