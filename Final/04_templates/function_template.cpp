#include <iostream>
#include <string>

using std::cout;
using std::endl;
using std::string;


template<class T> //template prefix
//template<typename T>      --> Also possbile
void swap1(T& v1, T& v2){
    T tmp = v1;
    v1 = v2;
    v2 = tmp;
}

class Person {
    public:
        Person() {cout << "Person defualt ctor called" << endl;}
        Person(string newname, int newstamina) : name(newname), stamina(newstamina) {cout << "Person ctor called" << endl;}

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

template<class T>
void letItIdentify(T man){ //Ofcourse the T must be the class that has identify as the member function
    man.identify();
}

int main(){
    int val1 = 1;
    int val2 = 2;
    swap1<int>(val1, val2);
    cout << "After swap1 " << val1 << val2 << endl;
    swap1(val1,val2);
    cout << "One more time " << val1 << val2 << endl;

    Person person1("Dave",1);
    Person* pperson = new Person("Elison",1);
    letItIdentify(person1);
    letItIdentify(*pperson); //Becuase in the letItIdentify() it has .operation(for obj)

    //Illegal
    //int a;
    //letItIdentify(a); -> Obviously int type don't have identify function.

    return 0;
}