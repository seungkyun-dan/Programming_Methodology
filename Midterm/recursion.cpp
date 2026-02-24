#include <iostream>

using std::cout;
using std::cin;
using std::endl;

void recursive_precall_print(int n){
    cout << "printing " << n << endl;
    if(n>0){
        recursive_precall_print(n-1);
    }
}

void recursive_postcall_print(int n){
    if(n>0){
        recursive_postcall_print(n-1);
    }
    cout << "postcall printing" << n << endl;
}

int fibonacci(int n){
    if(n==0 || n==1){
        return 1;
    }
    else{
        return fibonacci(n-1) + fibonacci(n-2);
    }
}

int binary_search(int array[], int left, int right, int searchkey){
    int size = right - left;
    if(left>right){
        return -1;
    }
    else{
         int mid = (left+right)/2;
         if(array[mid] == searchkey){
            return mid;
        }
        else if(searchkey < array[mid])
            return binary_search(array,left,mid-1,searchkey);
        else
            return binary_search(array,mid+1,right,searchkey);
    }
}

int main(){
    recursive_precall_print(5);
    recursive_postcall_print(5);
    cout << "Fibonacci: " << fibonacci(5) << endl;

    int array[5] = {1, 2, 3, 4, 5};
    int searchkey = 4;
    int index = binary_search(array,0,5,searchkey);
    cout << "The index of binary search is: " << index << endl;

    return 0;
}