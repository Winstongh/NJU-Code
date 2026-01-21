#include <iostream>
#include <string>

// 基类 Vehicle
class Vehicle {
protected:
    std::string name;
public:
    Vehicle(const std::string& name) : name(name) {}
    virtual void drive() const {
        std::cout << name << " ";
    }
};

// 子类 Car
class Car : public Vehicle {
public:
    Car(const std::string& name) : Vehicle(name) {}
    void drive() const override {
        Vehicle::drive();
        std::cout << "drive on road";
    }
};

// 子类 Boat
class Boat : public Vehicle {
public:
    Boat(const std::string& name) : Vehicle(name) {}
    void drive() const override {
        Vehicle::drive();
        std::cout << "drive on river";
    }
};

// 子类 AmphibianCar
class AmphibianCar : public Car, public Boat {
public:
    AmphibianCar(const std::string& name) : Car(name), Boat(name) {}
    void driveAsCar() const {
        Car::drive();
        std::cout << " as car";
    }
    void driveAsBoat() const {
        Boat::drive();
        std::cout << " as boat";
    }
};

int main() {
    // 测试样例1
    AmphibianCar* A = new AmphibianCar("My amphibian car");
    Car* CarMode = A;
    Boat* BoatMode = A;

    CarMode->drive(); // 将Car中的drive()方法重写为driveAsCar()
    BoatMode->drive(); // 将Boat中的drive()方法重写为driveAsBoat()

    return 0;
}
