#include <iostream>
#include <string>
using namespace std;
class Vehicle {
protected:
    string name;
public:
    Vehicle(string name): name(name) {};
    virtual void drive();
};
void Vehicle::drive(){
    cout << name << " ";
}

class Help:virtual public Vehicle{
    public:
    Help(string name): Vehicle(name){

    }
};

class Car : public Vehicle{
public:
    Car(string name1):Vehicle(name1){
        name=name1;
    }
    void drive()  override {
        Vehicle::drive();
        cout << "drive on road";
        if (dynamic_cast<Help*>(this)){
            cout << " as car";
        }
        cout<<endl;
    }
};
class Boat :virtual public Vehicle{
public:
    Boat(string name1):Vehicle(name1){
    }
    void drive() override {
        Vehicle::drive();
        cout << "drive on river";
        if (dynamic_cast<Car*>(this)){
            cout << " as boat";
        }
            cout<<endl;
    }
};
class AmphibianCar: public Car ,public Boat,public Help{
public:
    AmphibianCar(string name1):Car(name1),Boat(name1), Vehicle(name1),Help(name1){

    }
    void driveAsCar()  {
        cout <<Car::name<< " drive on road as car"<<endl;
    }
    void driveAsBoat(){
        cout<<Boat::name << " drive on river as boat"<<endl;
    }
};
int main(){
    Vehicle* C = new Car("My car");
    C->drive(); // 输出Vehicle name + " drive on road"

    Vehicle* B = new Boat("My boat");
    B->drive(); // 输出Vehicle name + " drive on river"

    AmphibianCar* A = new AmphibianCar("My amphibian car");
    A->driveAsCar(); // 输出Vehicle name + " drive on road as car"
    A->driveAsBoat(); // 输出Vehicle name + " drive on river as boat"
    return 0;
}