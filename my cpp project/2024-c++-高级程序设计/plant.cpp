//
// Created by chenwang on 2024/4/23.
//
#include<iostream>
using namespace std;
int arrplant1[10086]={0};
int arrplant2[10086]={0};
int num1=0;
int num2=0;
class Plant2;
class Plant1
{
private:
    int price; //该植物的价格，每个实体价格可能不一样
    int HP; //该植物的生命值，每个实体生命值可能不一样
    int numplant1;
public:

    void beAttacked(int x); //植物被x点伤害攻击，生命值应下降x

    Plant1(int p,int hp);//要完成的构造函数，另外也可以自行添加其他构造函数
    ~Plant1(); //析构函数
    friend void changePrice(Plant1& plant1, Plant2& plant2);
    friend int getTotalPrice(const Plant1& plant1, const Plant1& plant2);
    friend int getTotalPlant1Price();
};

class Plant2
{
private:
    int price; //该植物的价格，每个实体价格可能不一样
    int numplant2;

    int time1=0;
    int time2=0;

public:

    Plant2(int p); //要完成的构造函数，另外也可以自行添加其他构造函数
    ~Plant2(); //析构函数

    Plant2(int p,int t1,int t2); //需要完成的构造函数

    void func(int n);
    friend void changePrice(Plant1& plant1, Plant2& plant2);
    friend int getTotalPrice(const Plant1& plant1, const Plant1& plant2);
    friend int getTotalPlant2Num();
};


void changePrice(Plant1& plant1, Plant2& plant2);

//获得所有植物的总价格，包括所有Plant1实体和所有Plant2实体
int getTotalPrice();

//获得Plant1的两个实体的总价格
int getTotalPrice(const Plant1& plant1, const Plant1& plant2);

//获得Plant1的所有实体的总价格
int getTotalPlant1Price();

//获得Plant2的总数量
int getTotalPlant2Num();



//下面是todo

void Plant1::beAttacked(int x)
{
    HP-=x;
    if(HP<=0){
        price=0;
        HP=0;
        arrplant1[numplant1]=0;
    }
}

Plant1::Plant1(int p,int hp)
{
    price=p;
    HP=hp;
    numplant1=num1;
    arrplant1[num1]=p;
    num1++;
}
Plant1::~Plant1()
{
    price=0;
    HP=0;
    arrplant1[numplant1]=0;
}

Plant2::Plant2(int p)
{
   price=p;
   numplant2=num2;
   arrplant2[num2]=p;
   num2++;
}
Plant2::~Plant2()
{
    price=0;
    arrplant2[numplant2]=0;
}

void changePrice(Plant1& plant1, Plant2& plant2)
{
    int temp=plant1.price;
    plant1.price=plant2.price;
    arrplant1[plant1.numplant1]=plant2.price;
    plant2.price=temp;
    arrplant2[plant2.numplant2]=temp;
}

int getTotalPrice(){
    int sum1=0;
    int sum2=0;
    for(int i=0;i<num1;++i){
        sum1+=arrplant1[i];
    }
    for(int i=0;i<num2;++i){
        sum2+=arrplant2[i];
    }
    return sum1+sum2;
}

int getTotalPrice(const Plant1& plant1, const Plant1& plant2){
    return plant1.price+plant2.price;
}

int getTotalPlant1Price()
{
    int sum=0;
    for(int i=0;i<num1;++i){
        sum+=arrplant1[i];
    }
    return  sum;
}

//========
Plant2::Plant2(int p,int t1,int t2)
{
    price=p;
    time1=t1;
    time2=t2;
    numplant2=num2;
    arrplant2[num2]=p;
    num2++;
}


void Plant2::func(int n)
{
    int temp=n;
    while(temp>time2) {

        num2 += time2 - time1;
        temp-=1;
    }
    while(temp==0){
        num2+=temp-time1;
        temp--;
    }
}

int getTotalPlant2Num()
{
    return num2;
}
int main(){
    Plant2 t(4, 2, 4);
    t.func(6);

    cout << getTotalPlant2Num();

    return 0;
}