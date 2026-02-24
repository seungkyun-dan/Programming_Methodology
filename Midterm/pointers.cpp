#include <iostream>

using std::cout;
using std::cin;
using std::endl;

int* create_fill_array(int size);
void swap(int& first, int& second){

}
double& sampleFunction(double& variable){
    return variable;
}
struct Record{ // for Line 150
    int number;
    char grade;
};

int main(){
    int *pint1, *pint2, some_int;
    some_int = 20;
    pint1 = &some_int; // now pint1 has the address of some_int
    pint2 = pint1;
    *pint1 = 30;
    cout << *pint2 << endl;

    int *p1 = new int; // Creating new nameless variable and assign to p1
    int *p2;
    *p1 = 1111; // Now a nameless random variable assigned with value 1111
    p2=p1;
    p1 = new int; //Now p1 is pointing at other nameless variable (no longer pointing variable with value 1111)
    *p1 = 2222;
    cout << "addres of new int "<< p1 << endl;
    cout << "address of pointer " << &p1 << endl;
    delete p1;
    delete p2; //after deleting the pointer the new int is back to memory space (Destroy dynamic memory)
    // but it is still pointing the nameless variable

    cout << "Dangling pointers p1 " << *p1 << endl;
    cout << "Dangling pointers p2 " << *p2 << endl;

    p1 = nullptr;
    p2 = nullptr; // now the two pointer is pointing the null, meaning nothing
    
    int sum = 0;
    for(int i=0;i<1000;i++){
        int *tempPint = new int;
        *tempPint = i;
        sum += *tempPint;
        delete tempPint;
    }

    typedef int* intPtr;

    //Call by reference
    /*
    void swap(int& n1, int& n2){
        use n1, n2 in the func.
    }
    int main(){
        swap(n1,n2);
    }

    // Using pointer
    void swap(int* n1, int *n2){
        use *n1, *n2 in the func.
    }
    int main(){
        swap(&n1, &n2);
    }
    */

    int array[4] = {2, 0, 2, 4}; //array can be thought as a const pointer which always pointing the array[0]
     int *pointer = array; //Same as pointer = array, array = &array[0]
     for(int i=0;i<4;i++){
        cout << pointer[i] << endl; // Works same as array[i]
     }
     //We can think [] as a dereference symbol.
     cout << "Check: " << pointer[0] << "\t" << *pointer << endl;
     cout << "Check: " << pointer[1] << "\t" << *(pointer+1) << endl;

    //Dynamic Arrays
    int *arr_ptr;
    arr_ptr = new int[10];
    for(int i=0;i<10;i++){
        arr_ptr[i] = i;
    }
    for(int i=0;i<10;i++){
        cout << arr_ptr[i] << "\t";
    }
    cout << endl;
    //if we want to allocate bigger size allocate a new array my_ptr
    delete[] arr_ptr;
    arr_ptr = nullptr;
    arr_ptr =new int[100];
    for(int i=0;i<20;i++){
        arr_ptr[i] = i;
    }
    for(int i=0;i<20;i++){
        cout << arr_ptr[i] << "\t";
    }
    cout << endl;

    //Deleting the dynamic array
    delete[] arr_ptr;
    arr_ptr = NULL;

    int *plist;
    int size;
    cout << "Which size? " <<endl;
    cin >> size;
    plist = new int[size]; //We can use variables in the dynamic array
    for(int i=0;i<size;i++){
        plist[i] = i*2;
    }
    delete[] plist;
    plist = nullptr;

    int* returning_array = create_fill_array(size);
    for(int i=0;i<size;i++){
        cout << returning_array[i] << "\t";
    }
    cout << endl;

    //2D Arrays
    const int DIM_1D = 5;
    const int DIM_2D = 6;
    //int **twoD =new int*[DIM_1D]; //twoD pointer is pointing array size of 5 which each of them will be the row
    int **twoD;
    twoD = new int*[DIM_1D]; //===============================================================================================================
    for(int i=0;i<DIM_1D;i++){
        twoD[i] = new int[DIM_2D]; //twoD[i] infers ith pointer of twoD; meaning ith row. new int[DIM_2D]is pointer for first element length of DIM_2D
        //i.e. pointer = pointer relationship
    }
    for(int i=0;i<DIM_1D;i++){
        for(int j=0;j<DIM_2D;j++){
            twoD[i][j] = i+j*100;
        }
    }
    for(int i=0;i<DIM_1D;i++){
        cout << "The " << i << "th column is: ";
        for(int j=0;j<DIM_2D;j++){
            cout << twoD[i][j] << "\t";
        }
        cout << endl;
    }
    cout << endl;
    // **twoD is twoD[0][0]

    for(int i=0;i<DIM_1D;i++){
        delete[] twoD[i];
        twoD[i] = nullptr;
    }
    delete[] twoD;
    twoD = nullptr;

    int *test_pointer;
    test_pointer = new int[5];
    for(int i=0;i<5;i++){
        test_pointer[i] = i;
    }
    cout << "test_pointer + 2 = " << test_pointer + 2 << endl; // address of test_pointer[2]
    cout << "*test_pointer + 2 = " << *test_pointer + 2 << endl; // sum 2 to test_pointer[0]
    cout << "*(test_pointer + 3) = " << *(test_pointer + 3) << endl; // value of test_pointer[3]
    
    //Check the slide explaining the address of 2D array

    //Operator
    Record *p; //Pointer for variable type Record
    p = new Record; //new Record means pointer of new variable type Record 
    p->number = 2001;
    (*p).grade = 'A'; // () is necessary, The nameless variable, form of Record, is called by (*p)
    
    //Reference Variables
    double m =99;
    cout << sampleFunction(m) << endl; //prints out 99
    sampleFunction(m) = 42;
    cout << m << endl; // 42

    int my_int = 123;
    int &a = my_int;
    a--; //Change in a changes my_int itself
    cout << my_int << endl; 

    return 0;
}

int* create_fill_array(int size){
    int* new_array = new int[size];
    for(int i=0;i<size;i++){
        new_array[i] = 1;
    }
    return new_array; //returning the pointer(address of the array's first element)
}