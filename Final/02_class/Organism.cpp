#include <iostream>
using namespace std;

class Organism{
    public:
        Organism():age(1) {cout << "Org ctor called" << endl;}
        Organism(int newage):age(newage) {cout << "Org ctor called" << endl;}
        void live(){
            cout << "I live, therefore I am (for " << age << " years)" << endl;
        }
        ~Organism(){
            cout << "Org destructor called" << endl;
        }

    protected: //Mixture of private and public. Child class can access the protected member but others can't
        void incAge(){
            age++;
        }

    private:
        void decAge(){
            age--;
        }
        int age;
};

class Animal : public Organism{ //Now all public members in Organism can be used in Animal
    public:
        //Animal():speed(10) {} 
        Animal():speed(10), Organism(5) {cout << "Animal ctor called" << endl;}; //Constructors are not inherited but you can call the ctor of the base(parents) class
        //Animal(): Organism(), speed(10) {} -> Calls the default ctor of Organism
        //Animal(): speed(10) {} -> Calls the default ctor of Organism
        ~Animal(){
            cout << "Animal destructor called" << endl;
        }
        void move(){
            cout << "Move Move Move (" << speed << " km/h)" << endl;
            //age++ -> Illegal becuase it can't directly access or mutate the private member of Organism
            //It has to use the accessor(public member) of Organism
        }
        //Function Redefine
        void live(){
            cout << "Animal lives" << endl;
            //decAge(); --> Illegal, Derived class can't access to private member function
            incAge(); //Legal since the incAge() is protected member
        }
    private:
        int speed;
};

class Bird: public Animal{
    public:
        Bird() {cout << "Bird ctor called" << endl;} //The ctor will use default ctor of Animal and Organism
        ~Bird(){
            cout << "Bird destructor called" << endl;
        }
        void migrate(){
            incAge(); //The Descendant(Child's Child ...) class can access to protected members of Ancestor's
        }
        //Not only ctor but copy ctor, assignment ctor, destructor are not inherited so we should explicitly define them for dynamics
        //In case of destructor after calling the derived one, base::destructor is automatically called

    private:
};

int main(){
    Bird Jonathan; //The ctor is called in the order of Organism -> Animal -> Bird


    Organism someOrganism;
    someOrganism.live();

    Animal someAnimal;
    someAnimal.move();
    someAnimal.live(); //It calls the Animal::live()
    //If there are no member function live() in the Animal clas, it calls the live() in the class Organism.
    someAnimal.Organism::live(); // Calls the Organism::live()

    
    return 0;
}
