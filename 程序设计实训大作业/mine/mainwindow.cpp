#include "mainwindow.h"
#include <QPainter>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    // 创建场景
    scene = new QGraphicsScene(this);

    setCentralWidget(new QGraphicsView(scene)); // 将视图添加到主窗口

    // 定义敌人的移动路径（直线移动示例）
    QVector<QPoint> routine;
    routine << QPoint(500, 500) << QPoint(420, 500) << QPoint(420, 180)<<QPoint(300,180);
    // 创建敌人对象
    enemy = new Enemy(routine);
    scene->addItem(enemy); // 将敌人添加到场景中

    // 设置窗口的固定大小
    setFixedSize(1200, 800);
    scene->setSceneRect(0, 0, 1200, 800); // 设置场景的大小与窗口匹配
}

MainWindow::~MainWindow()
{
    delete scene; // 删除场景
}


