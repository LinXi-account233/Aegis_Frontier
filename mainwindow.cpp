#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "maininterface.h"
#include "levelchooseinterface.h"
#include "_game.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    this->resize(1920, 1080);

    startTimer(MSPF);
    SCENES = {new LevelChooseInterface(), new Game(), new MainMenuInterface()};
    currentIndex = bufferIndex = 2;
    scene =SCENES[currentIndex];
    scene->Initial();

    start = QTime::currentTime();
    end = QTime::currentTime();
    counter = 0;
    fps = 0.0f;

    QMediaPlaylist* playlist = new QMediaPlaylist(this);
    QMediaPlayer* player = new QMediaPlayer(this);

    QString musicPath = "qrc:/test/sound/bgm.mp3";

    playlist->addMedia(QUrl(musicPath));
    playlist->setPlaybackMode(QMediaPlaylist::CurrentItemInLoop);

    player->setPlaylist(playlist);
    player->setVolume(100);
    player->play();

    //QSound::play("D:\\desktop\\bgm.mp3");
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::timerEvent(QTimerEvent* event)
{
    if(flag)
    {
        close();
        return;
    }
    //场景转换
    if(currentIndex != bufferIndex)
    {
        currentIndex = bufferIndex;
        scene = SCENES[currentIndex];
        scene->Initial();
    }

    //FPS
    end = QTime::currentTime();
    int msec = start.msecsTo(end);
    if(msec >= 1000)
    {
        start = end;
        fps = (float)counter / msec * 1000.0f;
        counter = 0;
    }
    counter++;

    update();
}

void MainWindow::paintEvent(QPaintEvent *event)
{
    QPainter painter(this);
    QRect clientRect = this->geometry();
    QSizeF size = clientRect.size();
    size = QSizeF{size.width() / 1920.0f, size.height() / 1080.0f};

    painter.scale(size.width(), size.height());
    scene->FrameExcute(painter);

    QString buffer = "FPS: ";
    buffer += QString::number(fps);

    painter.save();
    {
        QFont font;
        font.setPointSize(8);
        font.setBold(true);
        painter.setFont(font);
        painter.drawText(QPoint(1750, 20), buffer);
    }
    painter.restore();
}

void MainWindow::mousePressEvent(QMouseEvent* event)
{
    QPoint pos = event->pos();
    pos.rx() *= 1920.0f / this->geometry().size().width();
    pos.ry() *= 1080.0f / this->geometry().size().height();
    scene->ProcessMouse(pos);
}

void Scene::ProcessMouse(QPoint pos){
    //空处理
}


