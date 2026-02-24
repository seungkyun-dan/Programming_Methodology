#include <iostream>

using namespace std;

//Non-member, Non-friend of class

class Money // 1 Galleon = 17 Sickles
{
    public:
        Money(int galleon);
        Money(int galleon, int sickle);
        void set(int galleon, int sickle);
        void output() const;
        int getGalleon() const;
        int getSickle() const;
        static const int SICKLES_PER_GALLEON;
        ostream& operator<<(ostream& outstream);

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

int Money::getGalleon()const{
    return galleon;
}
int Money::getSickle()const{
    return sickle;
}

ostream& Money::operator<<(ostream& outstream){
    outstream << galleon << "G " << sickle << "S" << endl;
    return outstream;
}

const Money operator+(const Money& money1, const Money& money2){
    //Get the Money class with constant call by reference
    //Summation inside is normal because the class is integer
    int sickles1 = money1.getSickle() + money1.getGalleon()*Money::SICKLES_PER_GALLEON;
    int sickles2 = money2.getSickle() + money2.getGalleon()*Money::SICKLES_PER_GALLEON;
    int sum_sickles = sickles1+sickles2;
    int sum_galleons = sum_sickles/Money::SICKLES_PER_GALLEON;
    //return nameless data
    return Money(sum_galleons,sum_sickles-Money::SICKLES_PER_GALLEON*sum_galleons);
}

bool operator==(const Money& money1, const Money& money2){
    int sickles1 = money1.getSickle() + money1.getGalleon()*Money::SICKLES_PER_GALLEON;
    int sickles2 = money2.getSickle() + money2.getGalleon()*Money::SICKLES_PER_GALLEON;
    return sickles1 == sickles2;
}

//- operator should be overloaded twice because of two operation a-b and -a
const Money operator-(const Money& money1, const Money& money2){
    int sickles1 = money1.getGalleon()*Money::SICKLES_PER_GALLEON + money1.getSickle();
    int sickles2 = money2.getGalleon()*Money::SICKLES_PER_GALLEON + money2.getSickle();
    int minus_sickles = sickles1 - sickles2;
    int minus_galleons = minus_sickles/Money::SICKLES_PER_GALLEON;
    return Money(minus_galleons, minus_sickles - minus_galleons*Money::SICKLES_PER_GALLEON);

}

const Money operator-(const Money& money1){
    return Money(-money1.getGalleon(),-money1.getSickle());
}

int main(){
    Money pocket1(4,8);
    Money pocket2(2,13);
    //Since it is sum between Money class, Operator is overloaded
    //The nameless data return from operator is assigned to sum
    Money sum = pocket1 + pocket2;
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

    //Automatic conversion
    Money sum2 = pocket2+10;
    //The 10 goes into the constructor Money(int galleon) automatically -> The ctor for one variable is needed
    //And then the operator overloading is conducted
    sum2.output();

    //This is avialable here but not in file 2 (using the operator overloading via member function)
    Money sum3 = 10+pocket2;
    sum3.output();

    
    sum3 = 10 + pocket2;
    
    sum3.output();

    sum3 = pocket2 + 10;

    sum3.output();

    return 0;

}

