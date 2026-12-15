#include "_turbar.h"
#include "turrent.h"

const int t_width = 90;
const int t_height = 90;

void TurBar::Draw(QPainter& painter)
{
    if(flag)
    {
        painter.save();
        {
            painter.translate(x, y);

            QRect DeleteBox{ -t_width / 2, -t_height / 2, t_width, -t_height};
            DeleteBox = DeleteBox.normalized();

            QBrush brush{QColor(128, 0, 0, 128), Qt::SolidPattern};
            painter.setBrush(brush);
            painter.drawRect(DeleteBox);
        }
        painter.restore();
        return;
    }

    painter.save();
    painter.translate(x, y);
    AppTurrent::Turrent turrent;
    turrent.px = 0;
    turrent.py = 0;
    turrent.width = t_width;
    turrent.height = t_height;
    for(auto& type_instance: AppTurrent::TurFactory::TurrentTypes.Types)
    {
        turrent.type = &type_instance.TypeInfo;
        type_instance.Instance->StaticDraw(turrent, painter);

        painter.save();
        {
            QString buffer = QString::number(turrent.type->price);
            QFont font;
            font.setPointSize(12);
            font.setBold(true);
            painter.setFont(font);
            painter.drawText(QPoint(turrent.px, -10), buffer);
        }
        painter.restore();

        turrent.px += turrent.width;
    }
    painter.restore();

    width = turrent.Left();
    height = t_height;
}

int TurBar::GetTurID(QPoint pos)
{
    pos.rx() -= x;

    if(pos.x() == width) return AppTurrent::TurFactory::TurrentTypes.Types[(width - 1) / t_width].TypeInfo.ID;
    if(pos.x() == 0) return AppTurrent::TurFactory::TurrentTypes.Types[0].TypeInfo.ID;
    return AppTurrent::TurFactory::TurrentTypes.Types[pos.x() / t_width].TypeInfo.ID;
}

bool TurBar::isDelete(QPoint pos)
{
    QRect DeleteBox{ x - t_width / 2, y - t_height / 2, t_width, -t_height};
    DeleteBox = DeleteBox.normalized();
    return DeleteBox.contains(pos);
}


