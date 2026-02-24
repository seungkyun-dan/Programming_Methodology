#include <iostream>

using std::cout;
using std::cin;
using std::endl;

void print_array(const int price_array[],int array_size){//use const modifier if we just want to get the value not to change it
    
    /*for(int num:price_array){
        cout << num <<endl;
    }*/
}

void print_matrix(int price_array[][2], int array_size){
    //price_array[][2] is the pointer pointing the first row pointer. And the pointer is having size of 2
    //array is ptrptr
    for(int i=0;i<2;i++){
        for(int j=0;j<2;j++){
            cout << price_array[i][j];
        }
        cout << endl;
    }
    cout << endl;
}


int main(){
    int my_array[4] = {1, 4, 6, 9}; //size has to be constant, not variable
    const int MAX_SCORE = 100;
    int score[MAX_SCORE]; // const int variable can be used
    int price[2][2] = {1,2,3,4};

    print_matrix(price,3);

    for(int num:my_array){
        cout << num << endl; //prints out 1, 4, 6, 9
    }

    //Memory
    short int a[6];
    //if address of a[0] starts at ~1023, short int uses 2bytes per variable so a[3]'s address starts at ~1023 + 2*3 = ~1029
    
    //To pass down the whole array just put the name(my_array) not the exact variable(i.e. my_array[3])
    print_array(my_array,4); // it passes the address of the first element
    //my_array = address of the first element (pointer)
    //price_array[] = pointer that is pointing the address of the array
    //works like call-by-reference but it is actually passing the address in call-by-value but since it is passing the address it works like one

    //seraching on arrays p.24~

    return 0;
}