#include "mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    // 创建场景
    scene = new QGraphicsScene(this);
    setCentralWidget(new QGraphicsView(scene)); // 将视图添加到主窗口

    // 定义敌人的移动路径（直线移动示例）
    QVector<QPoint> routine;
    routine << QPoint(50, 50) << QPoint(100, 100) << QPoint(150, 50) << QPoint(200, 200);

    // 创建敌人对象
    enemy = new Enemy(routine);
    scene->addItem(enemy); // 将敌人添加到场景中

    // 设置视图的大小和其他属性
    setFixedSize(400, 400);
    scene->setSceneRect(0, 0, 400, 400);
}

MainWindow::~MainWindow()
{
    delete scene; // 删除场景
}
