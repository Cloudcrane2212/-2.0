// 引入Qt应用程序头文件
#include <QApplication>
// 引入自定义主窗口
#include "mainwindow.h"

// 程序入口
int main(int argc, char *argv[])
{
    // 创建Qt应用程序实例
    QApplication app(argc, argv);
    // 创建主窗口对象
    MainWindow w;
    // 显示游戏窗口
    w.show();
    // 启动Qt事件循环，等待操作
    return app.exec();
}