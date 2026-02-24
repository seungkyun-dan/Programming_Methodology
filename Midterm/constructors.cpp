#include <iostream>

using std::cout;
using std::cin;
using std::endl;

// Reason of using constructor
// We can use set function but when we just want to initialize using constructor
// Constructor can't be use like variable(i.e. today.set(5,20))
// It can be also initialized like -- today = DayOfYear(5,20)
// It is automatically called when class is declared(e.g. DayOfYear today)
// In the upper case today is initiallized with default constructor. (Day ofYear today)
// Default constructor is not working if we declare other constructor (i.e. DayOfYear(int month, int day))
// So we should declare the default manually if we use other constructor.

//Consturctor
class DayOfYear{
    public:
        DayOfYear(); // No return type
        DayOfYear(int monthValue, int dayValue); // constructor -> no return, same name with class name
        void output();
        void set(int month, int day);
        int getDay();
        int getMonthNumber();
    private:
        int month;
        int day;
};

DayOfYear::DayOfYear():month(1),day(1) // Making default value as 1, 1 if no input is used in declarment it just gets 1, 1
{}

DayOfYear::DayOfYear(int monthValue, int dayValue){
    month = monthValue;
    day = dayValue;
}
int DayOfYear::getDay(){
    return day;
}
int DayOfYear::getMonthNumber(){
    return month-1;
}

//We can use constructor also like the following
/*
DayOfYear::DayOfYear(int monthValue, int dayValue):month(monthValue), day(dayValue)
{}
*/

void DayOfYear::set(int monthValue, int dayValue){
    month = monthValue;
    if(month<1 || month>12){
        cout << "Wrong Month" << endl;
        exit(1);
    }
    day = dayValue;
    if(day<1 || day>31){
        cout << "Wrong Day" << endl;
        exit(1);
    }
}
void DayOfYear::output(){
    cout << "Today is ";
    switch(month){
        case 1:
            cout << "Jan ";
            break;
        case 2:
            cout << "Feb ";
            break;
        case 3:
            cout << "May ";
            break;
        case 4:
            cout << "Apr ";
            break;
        default: // if there is no default nothing happens
            cout << "Im tired.";
            break;
    }
    cout << day << endl;
}


class Holiday{
    public:
        Holiday();
        Holiday(DayOfYear input, bool isOffDay);
        void output();
    private:
        DayOfYear date;
        bool isOffDay;
};

Holiday::Holiday(): isOffDay(false) //Date is not initialized so for the date, default constructor is called in DayOfYear
{}

Holiday::Holiday(DayOfYear input, bool isOffDay){
    date = input; //Using constructor of DayOfYear
    isOffDay = isOffDay;
}
//if we get the input variable as Holiday(int month, int day, bool isOffDay) --> Ofcourse in this case the input in main should be different
//We should initialize date as following 
//date = DayOfYear(month,day)

//Also can be written as
//Holiday::Holiday(int monthValue, int dayValue, bool isOffDay): date(monthValue,dayValue),isOffDay(isOffDay)
//{}
void Holiday::output(){
    date.output();
    cout << "we do ";
    if(isOffDay == 0){
        cout << "not ";
    }
    cout <<"take a dayoff"<< endl;
}

//Const modifier
//We use const modifier in call by reference because it is safer to keep the reference unchanged.
//It is better to use call by reference as many as we can because pointer is too powerful

class BankAccount{
    public:
    BankAccount();
    BankAccount(int account,int money);
    int getBalance() const;
    void output() const; //Now output function doesn't change the member variable
    //ever since using const modifier to output, every output() used in other memberfunction, const should be followed after the output();
    //InLine Member Function
    int getDollars() const {return balance;}
    
    private:
    int account_number;
    int balance;
};

BankAccount::BankAccount(){}

BankAccount::BankAccount(int account, int money){
    account_number = account;
    balance = money;
}

int BankAccount::getBalance() const{
    return balance;
}

void BankAccount::output() const{
    cout << "The account number is: " << account_number << endl;
    cout << "Balance: $" << balance << endl;
}

bool isLarger(const BankAccount& account1, const BankAccount& account2){ // the parameter now can only read. it is called by reference not by value because of speed.
    return(account1.getBalance()> account2.getBalance()); // getBalance() should be const since it is using const referecne.
}

int main(){
    DayOfYear today(3,20); // Calling a constructor
    //today.DayOfYear(5,20) <- Illegal way. leads to compile error
    DayOfYear tommorow;
    // The case that this is possible is only when 1) there is no constructor mentioned 2) If empty constructor is defined
    // If only the non default constructor is defined, it is impossible to use this kind of form
    DayOfYear yesterday;
    yesterday = DayOfYear(3,19);// If this line is missing tommorow will be initialized following the default constructor
    DayOfYear hint(4,5);
    Holiday treeday(hint,false);
    cout << "Today is ";
    today.output();
    treeday.output();

    Holiday myBirthday;
    myBirthday.output();

    BankAccount account1(110512, 800), account2(879101, 600);

    bool Compare = isLarger(account1, account2);
    int i= 0101;
    cout << i;
    return 0;
}
