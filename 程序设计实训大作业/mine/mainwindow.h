#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QGraphicsScene>
#include <QGraphicsView>
#include "Enemy.h"
#include"Obstacle.h"
#include"Deadalive.h"
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    // void paintEvent(QPaintEvent* event) override;
private:
    QGraphicsScene *scene;
    Enemy *enemy; // 敌人对象
    Obstacle *obstacle;
    DeadAlive *deadalive;
};

#endif // MAINWINDOW_H
