#ifndef PLAYER_H
#define PLAYER_H

#include <QObject>

class Player : public QObject
{
    Q_OBJECT


private:
    bool isLive;//是否死亡
    int money;//玩家拥有的金币数
    int lives;//当前生命值

public:
    explicit Player(QObject *parent = nullptr);
    void spendMoney(int amount);// 消耗金币
    void earnMoney(int amount);// 获得金币
    void loseLife();// 玩家失去生命 (顺便判断玩家是否失去所有生命)

signals:
};

#endif // PLAYER_H
