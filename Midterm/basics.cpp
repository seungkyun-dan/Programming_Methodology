#include <iostream>

using std::cin;
using std::cout;
using std::endl;

int main(){
    //arithmetic preciosion
    float answer1 = 10/4; // print outs 2
    float answer2 = 10.0/4; // prints out 2.5
    int meter = 20000;
    float price = 10000*((double)meter/13100); // double should be at the equation. Order is not a matter in fact
    cout << price << endl;
    price = 10000*(meter/13100.0);
    cout <<"What happens if double is at behind?: " << price << endl;

    //post, pre increment
    int n1 = 2;
    int var1 = 2*(n1++); // post
    int n2 = 2;
    int var2 = 2*(++n2); // pre
    cout << var1 << "\t" << n1 << endl;
    cout << var2 << "\t" << n2;

    return 0;
}