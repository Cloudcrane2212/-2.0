#include "mainwindow.h"
#include <QPainter>
#include <QKeyEvent>
#include <cstdlib>
#include <ctime>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    // 窗口大小
    setFixedSize(800, 600);

    // 玩家飞机初始位置
    px = 120;
    py = 300;

    // 按键状态
    keyUp = false;
    keyDown = false;

    // 游戏状态
    isGameOver = false;
    score = 0;

    // 随机数种子
    srand((unsigned)time(NULL));

    // 游戏主定时器：15ms 流畅刷新
    gameTimer = new QTimer(this);
    connect(gameTimer, &QTimer::timeout, this, &MainWindow::gameTick);
    gameTimer->start(15);

    // 每隔1200毫秒 随机生成一个新障碍物
    spawnTimer = new QTimer(this);
    connect(spawnTimer, &QTimer::timeout, this, &MainWindow::createObstacle);
    spawnTimer->start(1200);

    // 接收键盘焦点
    setFocusPolicy(Qt::StrongFocus);
}

MainWindow::~MainWindow()
{

}

// 随机生成障碍物
void MainWindow::createObstacle()
{
    if(isGameOver) return;

    Obstacle obs;
    // 从窗口右侧出来
    obs.x = 800;
    // 随机上下位置
    obs.y = rand() % 520;
    // 刚生成还没得分
    obs.scored = false;

    obsList.append(obs);
}

// 碰撞检测
void MainWindow::checkCollision()
{
    // 飞机包围盒
    QRect planeRect(px, py, 50, 40);

    for(auto &obs : obsList)
    {
        QRect obsRect(obs.x, obs.y, 50, 50);
        // 相撞
        if(planeRect.intersects(obsRect))
        {
            isGameOver = true;
            gameTimer->stop();
            spawnTimer->stop();
            return;
        }
    }
}

// 绘图
void MainWindow::paintEvent(QPaintEvent *e)
{
    Q_UNUSED(e);
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    // 画飞机
    p.setBrush(Qt::cyan);
    p.setPen(Qt::black);
    QPolygon plane;
    plane << QPoint(px+25, py)
          << QPoint(px,    py+40)
          << QPoint(px+10, py+30)
          << QPoint(px+25, py+35)
          << QPoint(px+40, py+30)
          << QPoint(px+50, py+40);
    p.drawPolygon(plane);

    // 画所有障碍物
    p.setBrush(Qt::red);
    for(auto &obs : obsList)
    {
        QPolygon spike;
        spike << QPoint(obs.x+25, obs.y)
              << QPoint(obs.x,    obs.y+50)
              << QPoint(obs.x+50, obs.y+50);
        p.drawPolygon(spike);
    }

    // 显示分数
    p.setPen(Qt::black);
    p.setFont(QFont("微软雅黑", 18));
    p.drawText(20, 30, "分数：" + QString::number(score));

    // 游戏结束文字
    if(isGameOver)
    {
        p.setPen(Qt::red);
        p.setFont(QFont("微软雅黑", 35));
        p.drawText(260, 300, "游戏结束");
    }
}

// 按键按下
void MainWindow::keyPressEvent(QKeyEvent *e)
{
    if(isGameOver) return;

    if(e->key() == Qt::Key_Up)
        keyUp = true;
    if(e->key() == Qt::Key_Down)
        keyDown = true;
}

// 按键松开
void MainWindow::keyReleaseEvent(QKeyEvent *e)
{
    if(e->key() == Qt::Key_Up)
        keyUp = false;
    if(e->key() == Qt::Key_Down)
        keyDown = false;
}

// 游戏每一帧更新
void MainWindow::gameTick()
{
    checkCollision();

    if(isGameOver)
    {
        update();
        return;
    }

    // 飞机流畅移动
    int speed = 3;
    if(keyUp)  py -= speed;
    if(keyDown) py += speed;

    // 边界限制
    if(py < 0) py = 0;
    if(py > 550) py = 550;

    // 遍历所有障碍物 左移
    for(int i = 0; i < obsList.size(); i++)
    {
        obsList[i].x -= 4;

        // 成功跨过障碍物 加分（只加一次）
        if(!obsList[i].scored && obsList[i].x + 50 < px)
        {
            score++;
            obsList[i].scored = true;
        }
    }

    // 删掉跑出屏幕的障碍物，节省内存
    for(int i = obsList.size() - 1; i >= 0; i--)
    {
        if(obsList[i].x < -60)
        {
            obsList.removeAt(i);
        }
    }

    update();
}