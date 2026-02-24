#include <iostream>
#include <string>
using namespace std;

class Person {
    public:
        Person() {cout << "Person defualt ctor called" << endl;}
        Person(string newname, int newstamina) : name(newname), stamina(newstamina) {cout << "Person ctor called" << endl;}

        //No need to virtual identify() here because it is only neccessary for the inherited classes
        //But we are using clumsy person, so I added.
        virtual void identify() {
            cout << "Here's " << name << endl;
        }

        virtual bool act() { //Check if the person can act and if he/she can, deduct the stamina and return true.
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

        //Now the compiler decide which identify() is called in the main() at the runtime
        virtual void identify() {
            cout << name << " is " << location << " meters away.\n"<< "Driver is " << driver->getName() << endl;
        }

        void setDriver(Person *person) {
            //If I set the random person (unlike passengers that we can manage), the original person obj will lose the indicator. (I guess)
            driver = person;
            cout << driver->getName() << " takes the driver's seat" << endl;
        }

        Person* getDriver() {
            return driver;
        }

        //Pure Virtual Function
        //virtual bool move() = 0; -> No definition needed.
        //Ever since the pure virtual function is declared in the class, the class is now called abstract class and the object can't be created
        
        virtual bool move() {
            cout << "It does not make sense to move a vehicle with no specific specification. Program abort." << endl;
            exit(1);
            return false;
        }

        virtual ~Vehicle() { //Since the Vehicle is taking control of the *driver, destructor is needed
            delete driver;
            //driver = nullptr; -> Why the nullptr is not usually mentioned in the destructor?
            //It should be virtual because if the Vehicle pointer is destructed, It will only call the ~Vehicle although the pointer is pointing to derived classes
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
        string name; //name for vehicle
        int location;
        Person *driver;
};

class Bicycle: public Vehicle{
    public:
        Bicycle(string newname, Person *driver): Vehicle(newname, driver) {cout << "Bicycle ctor called" << endl;} 
        //Since there are no default ctor in Vehicle, we initialized the Bicycle ctor as the code above
        bool move(){
            if(actDriver()){
                int newLocation = increaseLocation(1);
                //increaseLocation returns the increased location(save it to Vehicle's member at the same time)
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
                passengers[i] = nullptr; //Initializing each Person pointer to null so there can't be garbage if I print all of passengers
            }
        }

        ~Car() { //Destructor for Passenger double pointer
            for (int i = 0; i < max_passengers; ++i) {
                delete passengers[i];
            }
            delete[] passengers;
        }

        //Override is just to make sure that move() is declared virtual in the parant class.
        bool move() {//override{ //If it is declared as override but the vehicle's move() isn't declared virtual. Leads to compiler error (Just an insurance)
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
        cout << "A car; ";
        Vehicle::identify();
    }

    void fill(int fuelAmount) {
        fuel += fuelAmount;
    }

    bool useFuel() {
        if (fuel > 0) {
            fuel--;
            cout << "Fuel remaining: " << fuel << endl;
            return true;
        }
        else {
            return false;
        }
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
        //delete tmp; -> Automatically deleted at the end of the scope
    }

    void showPassengers() {
        for (int i = 0; i < max_passengers; ++i) {
            if (passengers[i] != nullptr) {
                passengers[i]->identify();
            }
        }
    }

    private:
        int num_passengers;
        int max_passengers;
        int fuel;
        Person** passengers; 
        //Double pointer to point the array of Person* which each Person* pointing Person class which is having of name and stamina
};

class FlyingCar : public Car {
    public:
        FlyingCar(string newname, Person* driver, int capacity) : Car(newname, driver, capacity), altitude(0) {cout << "FlyingCar ctor called" << endl;}

        bool move() {//override{
            if (useFuel() && actDriver()) {
                int newLocation = increaseLocation(10);
                int newAltitude = increaseAltitude();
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
        int increaseAltitude() {
            altitude ++;
            return altitude;
        }
        void crash() {
            altitude = 0;
            cout << "The flying car has crashed and is now at altitude " << altitude << "m" << endl;
        }

    private:
        int altitude;
};

class ClumsyPerson : public Person {
public:
    ClumsyPerson(string newname, int stamina) : Person(newname, stamina) {}

    void identify() override {
        cout << "Clumsy Person: " << endl;
        Person::identify();
    }

    bool act(){
        if (Person::act()) {  // Calls the base class act method
            if (rand() % 2 != 0) {  // 50% chance to fail
                cout << "Oops, a clumsy mistake" << endl;
                return false;
            }
            return true;
        }
        return false;
    }
};


int main(){
    //In this case we will use a Car pointed/referenced by Vehicle
    Car bigCar("First", new Person("papa",1), 4);
    Car smallCar("Second", new Person("me",1), 1);

    FlyingCar tester("Test",new Person("A",1),4);
    Car* ppcar = &tester;
    ppcar->move();

    //By the parent's pointer we can point to the child class // Not vice versa
    //is a relationship

    Vehicle* pcar = &bigCar; //Without virtual, compiler thinks it is Vehicle class object.
    Vehicle& scar = smallCar;
    //For the getDriver, it is only in the Vehicle class so it calls as we intended.
    pcar -> getDriver() -> identify();
    scar.getDriver() -> identify();

    pcar->move(); // Without other implementation it will just use the move() function in the Vehicle
    //It is because compiler never knows pcar is pointing at the car object.
    //We have to choose virtual infront of every function that is redefined (move, identify)
    //Now the compiler looks at which class the Vehicle pointer is pointing and find the appropriate class
    
    Car* pfcar = new FlyingCar("Sputnik", new Person("Laika",2),0);
    pfcar->move();
    //Although I didn't explicitly announced the move() in the Car virtual, 
    //Compiler automatically thinks every virual functions in the child class is also virtual
    //Unlike Vehicle part, this line references the move() in the FlyingCar as intended

    //FlyingCar* ibelieve = &bigCar; -> Illegal since Car is not necessarily a FlyingCar
    
    //Declaring the virtual function, additional momory for vtor is allocated for each object

    //Desturctor must be assigned virtual due to the following example
    Vehicle* ncar = new Car("Third", new Person("brother", 4),2);
    delete ncar;
    //If we don't declare ~Vehicle() as virtual, destructor only for Vehicle will be called
    //Then the **passenger will be left undeleted

    //Slicing
    //Without pointer assigning is only possible from child class to parent class
    FlyingCar Apollo("Apollo", new Person("BuzzAldrin",99),1);
    Apollo.pickupPassenger(new Person("Amstrong",9));
    Car MoonLander = Apollo; //MoonLander gets the variables of obj Apollo except for altitude
    
    //Apollo = MoonLander; -> Illegal since MoonLander doesn't have altitude variable.
    //Need a customized copy assignment which adds the altitude data

    //Clumsy Person Example
    Car* bird = new FlyingCar("Flappy", new ClumsyPerson("Us", 10), 0);
    bird->fill(10);  // Fill fuel before moving

    // Attempt to move the car multiple times
    bird->move();
    bird->move();
    bird->move();
    bird->move();
    bird->move();

    delete bird;  // Clean up

    return 0;


    return 0;
}