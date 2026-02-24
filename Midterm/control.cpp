#include <iostream>

using std::cout;
using std::cin;
using std::endl;

int main(){
    //indentation(tab) has no meaning
    int speed = 100;

    if(speed > 110)
        if(speed > 130)
            cout << "Speeding";
    else // this else is for speed>130 so although speed is 100 it is not printed
        cout << "Driving";
    //there is no else statement for if(speed >110)

    //Different way to use if-else
    int temperature = 30;
    if(temperature<-10)
        cout<<"Stay home" <<endl;
    else
        if(temperature < 0)
            cout << "cold" << endl;
        else
            if(temperature <20)
                cout << "mild" << endl;
            else
                cout << "it's hot" << endl;
    //boolean expression returns false = 0, true = 1
    //for other expressions flase = 0, true = any other number

    //short-circuit evaluation
    int x=5, y=0;
    if(x<0 && y++<10){ // x is non negative so the evaluation stops right away
        cout << "In range" << endl;
    }
    cout << y << endl; //the y++ above is not implemented so it is still 0
    
    // switch case
    int vehicleClass;
    double toll =0.0;
    cout << "enter the class of the vehicle 1 or 2" <<endl;
    cin >> vehicleClass;
    switch (vehicleClass){ //find the right case
        case 1: // doesn't handle range i.e. 1~3, only bool, int, char, enum
            cout << "Passenger" << endl;
            toll = 0.50;
            break;// if vehicleClass == 1 the statement is implemented and breaks the loop
        case 2:
            cout << "Bus" << endl;
            toll = 1.50;
            break;
        default: // acts as the else in the if-else statements
            cout <<"Unknown" << endl;
            break;
    }
    cout << "toll is $" << toll << "." << endl;
    // if there is no break, it continues to next case (not the default but the case right next to it)
    // if vehicleClass is 1 and break in case 1 is ommitted, it will print out the bus and then breaks the loop
    // sometimes useful

    char grade = 'a';
    switch(grade){
        case 'A':
        case 'a':
            cout << "Excellent" << endl;
            break;
    }// it enables the user to neglect the upper or lower case

    enum MonthLength {JAN_LENGTH = 31, FEB_LENGTH = 28};
    // if the value is not assigned 0,1,2... is assigned respectively
    // if 0 is assigned in the middle and without other additional assignment to later variable it goes 1,2,3 ...
    //On the case above, enum JAN_LENGTH has been assigned with the int 31, so everytime we call JAN_LENGTH the 31 will be implemented.
    cout << "The lenght of Jan is " << JAN_LENGTH << endl;

    //conditional operators
    int n1=0,n2=3;
    int max;
    if(n1 > n2)
        max =n1;
    else
        max =n2;
    // can be also written as
    max = (n1 > n2) ? n1 : n2;

    //while loop
    int countDown = 3;
    while(countDown-- > 0){
        cout << "During while loop count is " << countDown<<endl;
        cout << "Hello ";
    }//repeats while loop 3 times
    cout << countDown << endl; //CountDown becomes -1 because before breaking the loop countDown = 0 and it is unqualified.
    // But before breaking the loop the while form is initiated and it implements countDown -- again ==== -1

    cout << endl;

    //do-while
    //similar to while loop but the body is executed at leat once


    int count = 0;
    do{
        cout << "Hello ";
        count--;
    } while (count > 0);
    cout << endl;
    // althought the count == 0, it prints Hello once.
    // if count == 3 it loops exactly, 3 times.

    //using increments in while loop
    int numberOfItems = 7;
    int number = 1;
    int sum=0;
    while(number++ <=numberOfItems){ // number is increased right ater this bool statement
        sum+= number;
        cout << sum << endl;
        cout << number << endl;
    }
    cout << "sum is " << sum << "number is " << number;
    cout << endl;
    //final value of number is 9
    //it is because after number == 7, it continues last loop and become 8 at the bool
    //then it go backs to bool to check and since it is already 8 bool is false but after the statement number becomes 9
    
    for(int i=0;i<10;i++, cout << "Here is index "<<i<<endl){
        cout << i;
        cout << " ";
    } // i starts from 0 in the body
      // in the for statement for(~), i starts from 1 because it finish the previous statement i++ and then it is printed
      //the output first prints the body and next it prints "Here is ~"

    // break and continue
    // When break is used in the while loop in ends the loop
    // When continue is used in the while loop it go backs to while loop again
    

    return 0;
}
