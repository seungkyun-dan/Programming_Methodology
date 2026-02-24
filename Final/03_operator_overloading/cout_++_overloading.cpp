#include <iostream>

using namespace std;

//Instead of using class.set() or class.print() we can use cout and cin by overlaoding the operator << and >>
//in C++ we are using std::ostream cout and std::instream cin classtype(std~) object(cout)
/*
cout << "my birthday is" <<1995 << '\n' << endl;
For the first [cout << "my birthday is"]
we can think as operator<<(ostream& os, const string& str)
the next part is (cout << ~) << 1995, so the return type of the operator << should be ostream& again like the following
ostream& operator<<(ostream&os, const string& str)
So we can overload it again (in this time for the integer)
Same mechanism in cin also
*/
#include <iostream>

using namespace std;

//Non-member, Non-friend of class

class Money // 1 Galleon = 17 Sickles
{
    public:
        Money(): galleon(0), sickle(0) {}
        Money(int galleon);
        Money(int galleon, int sickle);
        void set(int galleon, int sickle);
        Money operator++(); //prefix(++a) , modify and return 
        Money operator++(int); //postfix(a++) , return and modify
        static const int SICKLES_PER_GALLEON;

    friend ostream& operator<<(ostream& outStream, const Money& money);
    //No const on the cin operator overloading
    friend istream& operator>>(istream& inStream, Money& money);

    private:
        int galleon;
        int sickle;
};

const int Money::SICKLES_PER_GALLEON = 17;

Money::Money(int galleon): galleon(galleon),sickle(0) {}
Money::Money(int galleon, int sickle): galleon(galleon), sickle(sickle) {}

void Money::set(int gal, int sic){
    galleon = gal;
    sickle = sic;
}

Money Money::operator++(){
    return Money(galleon,++sickle);
}

Money Money::operator++(int){
    return Money(galleon,sickle++);
}

//ostream class of output format.
ostream& operator<<(ostream& outStream, const Money& money){
    outStream << money.galleon << "G " <<money.sickle <<"S";
    return outStream;
    //return the same ostream type to output again
}

istream& operator>>(istream& inStream, Money& money){
    int galleon, sickle;
    char currency;
    inStream >> galleon >> currency;
    if(currency!= 'G'){
        cout <<"wrong currency! "<<endl;
        exit(1);
    }
    inStream >> sickle >> currency;
    if(currency!= 'S'){
        cout <<"wrong currency! "<<endl;
        exit(1);
    }
    money.set(galleon,sickle);
    //It is already initialized in main so we can't use ctor
    return inStream;
}

int main(){
    Money pocket1(1,1);
    Money pocket2;
    cin >> pocket1 >> pocket2; //In the terminal it is possible to write serially (ex.1G2S3G3S) ==========================> Why?
    cout << "There are " << pocket1 << "in pocket1" << endl;
    return 0;

}