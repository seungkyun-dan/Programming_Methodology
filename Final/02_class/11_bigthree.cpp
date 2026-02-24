#include <iostream>

using namespace std;

class DayOfYear{
    public:
        DayOfYear(): month(1), day(1) {cout<<month << "/" << day <<"\t" <<"Constructor called"<<endl;}
        DayOfYear(int monthValue): month(monthValue),day(1) {cout<<month << "/" << day <<"\t" <<"Constructor called"<<endl;}
        DayOfYear(int monthValue, int dayValue): month(monthValue), day(dayValue) {cout<<month << "/" << day <<"\t" <<"Constructor called"<<endl;}
        void output();
        void set(int month, int day);
        //Copy constructor
        DayOfYear(const DayOfYear& obj); //reference object
        //Copy Assignment Operator
        DayOfYear& operator=(const DayOfYear& obj);
        //Destructor
        ~DayOfYear();
    private:
        int month;
        int day;
};

void DayOfYear::output(){
    cout << month << " " << day << endl; 
}

void DayOfYear::set(int month, int day){
    this->month = month;
    this->day = day;
}

//If it is not mentioned, Default copy constructor is activated.
//So in this case the output of main function is same even if we delete the copy constructor
DayOfYear::DayOfYear(const DayOfYear& obj){ //Assigning each member of obj into sameDay in main func.
    month = obj.month;
    day = obj.day;
    cout << month << "/" << day <<"\t" << "Copy Constructor called" << endl; //To check if it is invoked
}
DayOfYear& DayOfYear::operator=(const DayOfYear& obj){
    month = obj.month;
    day = obj.day;
    cout << month << "/" << day <<"\t" << "Assign operator called" << endl;
    return *this;
}
DayOfYear::~DayOfYear(){
    cout<<"Destructor for" << month << "/" << day << endl;
}

//This function is using the call by value which we already know that in the function new memmory is allocated using the copy
//In this time we defined the copy constructor and wrote "Copy ~ called" So we can find out that in call by value function copy constructor is called
void non_member_output_value(DayOfYear obj){
    obj.output();
}
//But in call by reference the obj here isn't copied but pointing the same variable so copy is not executed
void non_member_output_ref(DayOfYear &obj){
    obj.output();
}

DayOfYear lastday(int month){
    return DayOfYear(month, 31);
    //First ctor is called, then in the return line it uses copy ctor to unnamed variable in main(lastday(12))
    //And then it destructs the unnamed variable in this scope
}


int main(){
    DayOfYear today(5,20);
    today.output();
    //Intializing with copy constructor
    DayOfYear sameDay(today); //copy constructor called
    DayOfYear thisDay = today; //copy constructor called
    DayOfYear thatDay = DayOfYear(today); //copy constructor called
    DayOfYear *tmp = new DayOfYear(today); //copy constructor called
    DayOfYear assignDay;
    assignDay = today; //Copy assignment operator is called
    delete tmp; //destructor for tmp
    
    today.set(1,1);
    today.output();
    thatDay = DayOfYear(3,3); //ctor -> assign -> destructor respectively (for the unnamed variable on the RHS)

    sameDay.output(); //Although changing the value of today into (1,1) the sameDay is still (5,20)

    //DayOfYear someDay = lastday(12); //In this line, first make an unnamed variable and move to lastday func.
    //Now the lastday(12) unnamed variable has 12/31 in the memory
    //But due to Copy Elision in the terminal Neither copy constructor nor assign operator is called

    DayOfYear someDay;
    someDay = lastday(12); // assign operator is called
    cout << "Checker" << endl;
    DayOfYear youToo = lastday(3);
    someDay.output();

    DayOfYear Aday = lastday(12); //ctor and copy ctor is called once respectively ============================= Seems wierd, only ctor for lastday is called

    non_member_output_value(today); // copy constructor called
    non_member_output_ref(today); // copy constructor not called

    cout << "The example " << endl;

    non_member_output_value(lastday(3));
    //non_member_output_ref(lastday(3)); -> this occurs the compiler error 
    //First in the lastday(3), go into the lastday function and construct 3/31 
    //-> in return part copy ctor to assign 3/31 into variable in unnamed variable in the main
    //destruct of the unnamed variable inside the lastday func is done at the end of whole line. (the latest execution)
    //Now for the non_member~, copy ctor to the variable in the non_mem~ func. because it is call by value
    //And at the end the copied variable obj is destructed
    //As the line ended in the main(), the temporary unnamed variable is destructed right away.

    //Considering the Copy Elision it only outputs the constructor =========== But why??


    return 0; //Destructor for all DayOfYear typed objects the order can be thought as stack in order of declarment
}