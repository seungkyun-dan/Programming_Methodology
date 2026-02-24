#include <iostream>
#include <string>
using namespace std;

class Person {
    public:
        Person() {cout << "Person defualt ctor called" << endl;}
        Person(string newname, int newstamina) : name(newname), stamina(newstamina) {cout << "Person ctor called" << endl;}
        ~Person() {cout << "Person destructor called" << endl;}
        void identify() {
            cout << "Here's " << name << endl;
        }

        bool act() {
            if (stamina > 0) {
                stamina--;
                return true;
            }
            else {
                return false;
            }
        }

        string getName(){
            return name;
        }

        void rest() {
            stamina++;
        }

    private:
        string name;
        int stamina;
};

class Vehicle {
    public:
        Vehicle(string newname, Person *driver): name(newname), driver(driver), location(0) {cout << "Vehicle ctor called" << endl;}
        void identify() {
            cout << name << " is " << location << " meters away.\n"<< "Driver is " << driver->getName() << endl;
        }

        void setDriver(Person *person) {
            driver = person;
            cout << driver->getName() << " takes the driver's seat" << endl;
        }

        Person* getDriver() {
            return driver;
        }

        bool move() {
            cout << "It does not make sense to move a vehicle with no specific specification. Program abort." << endl;
            exit(1);
            return false;
        }

        ~Vehicle() { //Since the Vehicle is taking control of the *driver, destructor is needed
            cout << "Vehicle destructor called" << endl;
            delete driver;
            //driver = nullptr; -> Why the nullptr is not usually mentioned in the destructor?
        }

    protected:
        int getLocation(){
            return location;
        }
        bool actDriver() {
            return driver->act();
        }
        int increaseLocation(int distance) {
            location += distance;
            return location;
        }

    private:
        string name;
        int location;
        Person *driver;
};

class Bicycle: public Vehicle{
    public:
        Bicycle(string newname, Person *driver): Vehicle(newname, driver) {cout << "Bicycle ctor called" << endl;} 
        //Since there are no default ctor in Vehicle, we initialized the Bicycle ctor as the code above
        ~Bicycle() {cout << "Bicycle destructor called" << endl;}
        bool move(){
            if(actDriver()){
                int newLocation = increaseLocation(1); //The private member location in the Vehicle is increased by the Vehicle's protected function
                cout << "the bike moves to location" << newLocation << endl;
                return true;
            }
            else{
                cout << "Bike fails to move due to lack of stamina" << endl;
                return false;
            }
        }
        void identify(){
            cout << "A bicycle ";
            Vehicle::identify();
        }
};


class Car : public Vehicle {
    public:
        Car(string newname, Person* driver, int capacity): Vehicle(newname, driver), max_passengers(capacity), num_passengers(0), fuel(0) {
            cout << "Car ctor called" << endl;
            passengers = new Person*[capacity]; //Double pointer containing array for each Person pointer (size of capacity)
            for (int i = 0; i < capacity; ++i) {
                passengers[i] = nullptr; 
                //Initializing each Person pointer to null so there can't be garbage if I print all of the passengers without appropriate scope
            }
        }

        ~Car() { //Destructor for Passenger double pointer
            cout << "Car destructor called" << endl;
            for (int i = 0; i < max_passengers; ++i) {
                delete passengers[i];
            }
            delete[] passengers;
        }

        bool move(){
            if (useFuel() && actDriver()) { //Check the fuel(in Car) and driver(in Vehicle's helper(protected))
                int newLocation = increaseLocation(1);
                cout << "The car moves to location " << newLocation << endl;
                return true;
            }
            else{
                cout << "Car fails to move. Can be from fuel or the driver" << endl;
                return false;
            }   
        }

        void identify() {
            cout << "A car: ";
            Vehicle::identify(); // Assuming Vehicle has a method to getDriver
        }

        void fill(int fuelAmount) {
            fuel += fuelAmount;
        }

    void pickupPassenger(Person* person) {//bool pickupPassenger(Person* person)
        if (num_passengers < max_passengers) {
            passengers[num_passengers++] = person;
            cout << person->getName() << " gets in" << endl;
            //return true;
        } else {
            cout << "The vehicle is full" << endl;
            //return false;
        }
    }

    void switchDriver(int passengerId) {
        Person* tmp = getDriver();
        setDriver(passengers[passengerId]);
        passengers[passengerId] = tmp;
        //delete tmp; -> This is done automatically as soon as getting out of scope
    }

    void showPassengers() {
        for (int i = 0; i < max_passengers; ++i) {
            if (passengers[i] != nullptr) {
                passengers[i]->identify();
            }
        }
    }

    protected:
        bool useFuel() {
            if (fuel > 0) {
                cout << "Fuel remaining before: " << fuel << endl;
                fuel--;
                cout << "Fuel remaining now: " << fuel << endl;
                return true;
            }
            else {
                return false;
            }
        }
        
    private:
        int num_passengers;
        int max_passengers;
        int fuel;
        Person** passengers; 
        //Double pointer to point the array of Person* which each Person* pointing Person class which is having each name and stamina
        //Passengers only, driver pointer is explicitly defined in the vehicle class.
};

class FlyingCar : public Car {
    public:
        FlyingCar(string newname, Person* driver, int capacity) : Car(newname, driver, capacity), altitude(0) {cout << "FlyingCar ctor called" << endl;}
        ~FlyingCar() {cout << "FlyingCar destructor called" << endl;}
        bool move(){
            if (useFuel() && actDriver()) {
                int newLocation = increaseLocation(10);
                int newAltitude = increaseAltitude(1);
                cout << "The flying car moves to " << newLocation << "m away and " << newAltitude << "m high" << endl;
                return true;
            }
            else {
                cout << "The flying car crashes. Can be from fuel or the driver" << endl;
                crash();
                return false;
            }
        }

        void identify(){
            cout << "A flying car; ";
            Car::identify();
        }

    protected:
        int increaseAltitude(int distance) {
            altitude += distance;
            return altitude;
        }
        void crash() {
            altitude = 0;
            cout << "The flying car has crashed and is now at altitude " << altitude << "m" << endl;
        }

    private:
        int altitude;
};


int main(){
    //Test main for bicycle
    Person *rider = new Person("Mask",2); //Person ctor called
    Bicycle bike("Sing", rider); // Vehicle, Bike ctor called respectively
    bike.move();
    bike.move();
    bike.move();

    //Test main for Car
    Person *person1 = new Person("Minji", 1);
    Person *person2 = new Person("Hani", 1);
    Person *person3 = new Person("Daniel", 1);
    Person *person4 = new Person("Justin", 1);
    Car mycar("Bumblebee", person1, 2);
    mycar.identify();
    mycar.pickupPassenger(person2);
    mycar.pickupPassenger(person3);
    mycar.pickupPassenger(person4); // This one should fail as car capacity is 2
    mycar.fill(3);
    mycar.move();
    mycar.move();
    mycar.switchDriver(1); // Switching driver to person2
    mycar.move();
    mycar.showPassengers();
    // Clean up
    delete person4; // Note: this cleanup assumes car correctly manages all passengers it owns

    //Test main for FlyingCar
    Person* me = new Person("Jinho", 12);
    FlyingCar bird("mybird", me, 4);
    bird.fill(2);
    bird.move();
    bird.move();
    bird.move();
    bird.fill(1);
    bird.move();
    
    return 0;
}

