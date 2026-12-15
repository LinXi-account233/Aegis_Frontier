#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "_framework.h"

class Scene
{
public:

    Scene() = default;
    virtual ~Scene() = default;
    virtual void FrameExcute(QPainter& painter) = 0;
    virtual void ProcessMouse(QPoint pos);
    virtual void Initial() = 0;
};

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT
private:

    inline static int bufferIndex = 0;
    inline static int currentIndex = 0;
    Scene* scene = nullptr;
    std::vector<Scene*> SCENES{nullptr};

    QTime start;
    QTime end;
    frame counter;
    float fps;

public:

    inline static int flag = 0;

    inline static void ChangeSence(int index)
    {
        bufferIndex = index;
    }
    void mousePressEvent(QMouseEvent* event) override;
    void timerEvent(QTimerEvent* event) override;
    void paintEvent(QPaintEvent* event) override;

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private:
    Ui::MainWindow *ui;
};
#endif // MAINWINDOW_H
