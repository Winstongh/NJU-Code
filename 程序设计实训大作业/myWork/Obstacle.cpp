#include "obstacle.h"



Obstacle::Obstacle(int price_, int health_, QWidget *parent)
{
    price=price_;
    health=health_;
}

void Obstacle::checkIfDead(int damage)
{
    if(health>0){
        health-=damage;

        if(health<=0){
            emit isDamaged(price);
        }
    }
}
