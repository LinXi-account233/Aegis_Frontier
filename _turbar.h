#ifndef _TURBAR_H
#define _TURBAR_H

#include "_framework.h"
class TurBar
{
private:
public:
    TurBar() = default;
    void Draw(QPainter& painter);
    int GetTurID(QPoint pos);
    bool isDelete(QPoint pos);

    bool visible = false;
    int flag = 0;
    int x = 0;
    int y = 0;
    int width = 0;
    int height = 0;
};

#endif // _TURBAR_H
