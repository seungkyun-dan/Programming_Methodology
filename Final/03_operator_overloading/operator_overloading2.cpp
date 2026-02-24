#include <iostream>

using namespace std;

//Via member of a class
//No need to use to accessor because it is inside the member function and in the member function we can call other object's private member variable

class Money // 1 Galleon = 17 Sickles
{
    public:
        Money(int galleon);
        Money(int galleon, int sickle);
        void set(int galleon, int sickle);
        void output() const;
        static const int SICKLES_PER_GALLEON;
        const Money operator+(const Money& money2) const; //Watch out for notations of const
        bool operator==(const Money& money2) const;
        const Money operator-(const Money& money2); // Putting the const after the function is unnecassary but recommended
        const Money operator-();

        //Other operators
        //&&, || operators work with boolean types but if it is overloaded it no longer follows short circuit evaluation
        //Function call operator ()
        void operator()(int a); // An operator that is adding 40 sickles

    private:
        int galleon;
        int sickle;
};

const int Money::SICKLES_PER_GALLEON = 17;

Money::Money(int galleon): galleon(galleon),sickle(0) {}
Money::Money(int galleon, int sickle): galleon(galleon), sickle(sickle) {}

void Money::set(int galleon, int sickle){
    galleon = galleon;
    sickle = sickle;
}

void Money::output()const{
    cout << galleon  << " G " << sickle << " S " << endl;
}

void Money::operator()(int a){
    sickle += a;
    int increased_galleon = sickle/Money::SICKLES_PER_GALLEON;
    galleon = galleon+ increased_galleon;
    sickle = sickle - increased_galleon*Money::SICKLES_PER_GALLEON;
}

const Money Money::operator+(const Money& money2) const{ //Now this member function can only use the const functions inside
    //Get the Money class with constant call by reference
    //Summation inside is normal because the class is integer
    int sickles1 = sickle + this->galleon*Money::SICKLES_PER_GALLEON;
    int sickles2 = money2.sickle + money2.galleon*Money::SICKLES_PER_GALLEON;
    int sum_sickles = sickles1+sickles2;
    int sum_galleons = sum_sickles/Money::SICKLES_PER_GALLEON;
    //return nameless data
    return Money(sum_galleons,sum_sickles-Money::SICKLES_PER_GALLEON*sum_galleons);
}

bool Money::operator==(const Money& money2) const{ //It is member function so it can access to private variables
    int sickles1 = sickle + galleon*Money::SICKLES_PER_GALLEON;
    int sickles2 = money2.sickle + money2.galleon*Money::SICKLES_PER_GALLEON;
    if(sickles1 == sickles2){
        return 1;
    }
    else return 0;
}

//- operator should be overloaded twice because of two operation a-b and -a
const Money Money::operator-(const Money& money2){
    int sickles1 = galleon*Money::SICKLES_PER_GALLEON + sickle;
    int sickles2 = money2.galleon*Money::SICKLES_PER_GALLEON + money2.sickle;
    int minus_sickles = sickles1 - sickles2;
    int minus_galleons = minus_sickles/Money::SICKLES_PER_GALLEON;
    return Money(minus_galleons, minus_sickles - minus_galleons*Money::SICKLES_PER_GALLEON);
}

const Money Money::operator-(){
    return Money(-galleon,-sickle);
}

int main(){
    Money pocket1(4,8);
    Money pocket2(2,13);
    Money pocket3(3); //In this case the new overloaded operator() is not called, constructor is called instead
    //Since it is sum between Money class, Operator is overloaded
    //The nameless data return from operator is assigned to sum
    Money sum = pocket1 + pocket2; // Same as pocket1.+(pocket2);
    //If the + operator is not const, Following line can work and it is clearly a mistake
    //(pocket1+pocket2).set(0,0);
    (pocket1+pocket2).output(); //-> This is available but we can only get the output. This is anonymous variable so we can't call it again.
    //sum.set(0,0) is still fine although there is const modifier
    cout << "Is it same?: " /*<<std::ios::boolalpha*/ << (pocket1 == pocket2) << endl;

    Money minus = pocket2-pocket1;
    //in the operator function, minus_sickles = -29 and minus_galleons = -29/17 = -1 and the remainings are - 12
    cout << "The difference is ";
    minus.output();

    cout << "The negative amount of 1st pocket is ";
    (-pocket1).output();

    pocket1(51);
    pocket1.output();

    pocket3.output();

    //Automatic conversion
    Money sum2 = pocket2+10;
    //The 10 goes into the constructor Money(int galleon) automatically
    //And then the operator overloading is conducted
    sum2.output();

    //But following is not allowed
    //Money sum3 = 10 + pocket2;
    //sum2 is available because the Money constructor is infront, so it can call the overloaded operator in the first place
    //sum3 starts with 10 which is not the Money class, so it cannot enter the member function (ppt.26)
    return 0;
}

