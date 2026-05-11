#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTimer>
#include <QList>
#include <QRect>

// 障碍物结构体
struct Obstacle
{
    int x;
    int y;
    bool scored; // 是否已经得过分数
};

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

protected:
    void paintEvent(QPaintEvent *e);
    void keyPressEvent(QKeyEvent *e);
    void keyReleaseEvent(QKeyEvent *e);

private slots:
    void gameTick();
    void createObstacle();   // 随机生成障碍物
    void checkCollision();   // 碰撞检测

private:
    int px, py;
    bool keyUp, keyDown;
    bool isGameOver;

    QList<Obstacle> obsList; // 障碍物列表
    int score;               // 得分

    QTimer *gameTimer;
    QTimer *spawnTimer;      // 生成障碍物定时器
};

#endif // MAINWINDOW_H