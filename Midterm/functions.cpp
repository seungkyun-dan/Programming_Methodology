#include <iostream>
//to turn off the assert put following line before the cassert
#define NDEBUG
#include <cassert>

using std::cout;
using std::cin;
using std::endl;

// semicolon is needed for the function declaration
double totalCost(int numberParameter, double priceParameter);
//Default arguement
double volume(int length, int width=1, int height=1);

void forsure(char a){
    a='A';
    cout << "welcome" << endl;
    cout << a << endl;
}

int main(){
    //function
    double price, bill_pizza, bill_apple;
    int number;
    price = 11.0;
    number = 2;
    bill_pizza = totalCost(price,number); // variables are called 'Argument'

    int a = 3;
    forsure(a);

    //Scope rules
    //Variables and constants are valid within its curly brace
    //Local variable always wins
    //PPT 3. pg.28 the line for @H is 100 since some_var =1000; is having a scope only for inside of if statement.

    //call by value
    //if we use call by value and modify the value in the function, the variable change only in the function.
    //it has same parameter name but it is different data from the main, it has different address

    //call by reference
    //function ex: void swap(int &first, int &second)
    //it gets the address of the variable in the main function
    //if we modify the variable in function it changes the same variable in the main because it is exact same variable(with same address)
    //if we don't want the variable to change in the function we can put const infront of it
    //i.e. const int &slice_parameter -> if the function modifies the variable the compiler prints error

    //Function overloading
    //if there is no exact match in parameter, it converts to suitable function
    //But for ambiguous case such as (int,int) -> (int, double),(double, int) not sure which one to choose -> compiler prints ambiguous
    //different number of parameter is allowed
    //double ave(double n1, double n2); and double ave(double n1, double n2, double n3)
    //different parameter types are allowed

    //different return type is not allowed.
    //For example if two functions with same input parameters but with different return type is defined the compiler don't know which one to call and get a return

    //different type specifier is not allowed.
    //double ave(double n1, double n2); and double ave(double& n1, const double n2, double n3)
    


    //Default arguement
    cout << volume(5) << endl; // returns 5*1*1
    cout << volume(5,3) << endl; // returns 5*3*1
    //Assert for debugging
    cout << volume(-2) << endl; // comfiler prints 'Assertion failed: ~~'


    return 0;
}

double totalCost(int numberParameter, double priceParameter){ //variables are called 'Parameter'
    const double TAXRATE = 0.05;
    double subtotal = priceParameter*numberParameter;
    int cost = subtotal*(1+TAXRATE);
    return cost;
}

double volume(int length, int width, int height){
    assert(length > 0 && width > 0 && height >0); // #include is need for this func.
    return length*width*height;
}