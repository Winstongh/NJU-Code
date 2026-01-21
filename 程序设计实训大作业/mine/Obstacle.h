#ifndef OBSTACLE_H
#define OBSTACLE_H

#include <QWidget>
#include <QGraphicsItem>
#include<QPixmap>
#include<QPoint>
#include<QPainter>
#include"Enemy.h"
class Obstacle : public Enemy
{
    Q_OBJECT
private:
    int type;
    QPoint pos;

public:
    explicit Obstacle(int type_,QVector<QPoint> routine_, QGraphicsItem *parent = nullptr);
    void takeDamage  (int damage_) override;//击碎发出信号
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget = nullptr) override;
    // 绘制障碍物
    bool isEnemy() override {return false;}
    ~Obstacle(){emit destory();}

signals:
    void isDamaged(int price);
    void destory();
public slots:
    void receive(int damage_,int type);//可能有bug
};

#endif // OBSTACLE_H


// protected:
//

// int reward; // 击败后给玩家的奖励（金币）
// QTimer *moveTimer; // 定时器用于控制移动
// QPoint pos0; // 当前位置
// QVector<QPoint> routine; // 敌人的移动路径
// QString path; // 图片路径
// QPixmap enemyPix; // 敌人的图片
// bool enemyType;//0是人，1是异鬼
// bool isFire;//是否点燃
// int fireCount;
// QGraphicsTextItem* healthDisplay;
// public:

// explicit Enemy(const QVector<QPoint>& routine_, QGraphicsItem *parent = nullptr); // 构造函数，传入路径
// void move(); // 移动到下一个位置
// virtual void takeDamage(int damage_); // 接受伤害，检查是否死亡，死亡则触发信号

// // 重写 QGraphicsItem 的虚函数
// QRectF boundingRect() const override; // 返回项的边界矩形
// void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override; // 绘制项
// void updateHealthDisplay();
// virtual void enemyPause(){moveTimer->stop();};
// virtual void enemyResume(){moveTimer->start();};
// virtual bool isEnemy(){return true;};
// ~Enemy(){emit destroy();}
// signals:
// void isArrived(int damage_,Enemy* toBeDelete); // 敌人进入基地的信号
// void isDead(int reward_,Enemy* toBeDelete); // 敌人被击败的信号
// void destroy();
// public slots:
// void receive(int damage_,int type);
// void receiveSnow(int damage_);
