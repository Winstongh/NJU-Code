#ifndef OBSTACLE_H
#define OBSTACLE_H

#include <QWidget>

class Obstacle : public QWidget
{
    Q_OBJECT
private:

    QString path;//图片路径
    int price;//被击碎后给予玩家的金币
    int health;//生命值
public:
    explicit Obstacle(int price,int health,QWidget *parent = nullptr);

    void checkIfDead(int damage);//击碎发出信号

signals:
    void isDamaged(int price);
};

#endif // OBSTACLE_H
