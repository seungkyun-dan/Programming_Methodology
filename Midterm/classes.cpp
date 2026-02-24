#include <iostream>

using std::cout;
using std::cin;
using std::endl;

/*struct Student{
    int id;
    int math;
    int science;
}; //semi column is needed

void print_student(Student input_student){
    cout << "===Student " << input_student.id <<" ===" << endl;
    cout << "Math: " << input_student.math << endl;
    cout << "Science: " << input_student.science << endl;
}

Student make_fake_student(Student input_student){   //call by value
    input_student.id += 1;
    input_student.math -= 10;
    input_student.science -= 5;
    Student fake = input_student;
    return fake;
}

int main(){
    Student jinho = {202512345, 100, 100}; //initialization
    Student homer = {202567890, 85, 72};
    print_student(jinho);
    Student jimho = make_fake_student(jinho);
    print_student(jimho);

    double avg_math = (jinho.math + homer.math)/3.0;
    cout << "avg of math is " << avg_math << endl;

    return 0;
}*/


/*
enum Rank{
    IRON, BRONZE, SILVER, GOLD
};
struct Student{
    int age;
    Rank current_rank;
};
struct Clan{
    Student top;
    Student mid;
};

int main(){
    Student homer = {16, GOLD};
    Student bart = {10,SILVER};

    Clan Snu = {homer, bart};
    double average = (Snu.top.age + Snu.mid.age)/2.0;
    cout << "The average age is " << average << endl;
    int rank_average = (Snu.top.current_rank + Snu.mid.current_rank)/2;
    cout << "The average rank is " << rank_average << endl;
    return 0;
}*/

class DayOfYear{
    public:
        void output(); // Accessor member function - Allow object to read function
        void set(int month, int day); // Mutator member function - Allow object to change data

    private: // Only accessed inside the class using the member function
        int month;
        int day;
};

void DayOfYear::set(int newMonth, int newDay){ // in the main func. get the new date
    month = newMonth;
    day = newDay; // change the month and day of the class dayOfYear
    if(month < 1 || month > 12 || day < 1 || day > 31){
        cout << "Wrong day or month" << endl;
        exit(1);
    }
}

void DayOfYear::output(){ //Can use member variable(month, day) without announcing and using the class operator ~.month
    switch(month){
        case 1:
            cout << "January ";
            break;
        case 3:
            cout << "March ";
            break;
        case 4:
            cout << "April ";
            break;
        default:
            cout << "something wrong with your month!" << endl;
            break;
    }
    cout << day << endl;
}

int main(){
    DayOfYear today, my_birthday;
    today.set(4,4); //use the set func. in the class of today
    my_birthday.set(3,2);
    // With encapsulation(setting the variables private in class), It can prevent from misuse or unintended modificaion in main func.
    // Since we have to use member func. to approach the variable in class, we can check whether the input is in right form by codes inside
    cout << "Today is ";
    today.output();
    cout << "My BD is ";
    my_birthday.output();
    
    return 0;
}