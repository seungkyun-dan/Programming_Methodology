#include <iostream>

using namespace std;

class IntVector{
    public:
        IntVector();
        IntVector(int capacity);
        void push_back(int item);
        int size(){
            return array_size;
        }
        int capacity(){
            return array_capacity;
        }
        int& at(int index);
        int& operator[](int index);
        IntVector(const IntVector& obj);
        IntVector& operator=(const IntVector& obj);
        ~IntVector();
    private:
        int array_size;
        int array_capacity;
        int *intarray;
};

IntVector::IntVector(){
    array_size = 0;
    array_capacity = 2;
    intarray = new int[array_capacity];
}
IntVector::IntVector(int capacity){
    array_size = 0;
    array_capacity = capacity;
    intarray = new int[array_capacity];
}

/*void IntVector::push_back(int item){
    intarray[array_size++] = item;
    if(array_size>=array_capacity){
        array_capacity *=2;
        int* tmp = new int[array_capacity];
        for(int i=0;i<array_size;i++){
            tmp[i] = intarray[i];
        }
        delete[] intarray;
        intarray = tmp;
    }
}*/

void IntVector::push_back(int item){
    intarray[array_size++] = item;
    if(array_size>=array_capacity){
        int* tmp = new int[array_capacity*2];
        for(int i=0;i<array_capacity;i++){
            tmp[i] = intarray[i];
        }
        delete[] intarray;
        intarray = tmp; //이렇게 되면 도식화된 그림 어떻게 되나. 둘 다 포인터.
        array_capacity *= 2;
    }
}

int& IntVector::operator[](int index){
    return at(index);
}

int& IntVector::at(int index){
    if(index >= array_size){
        cout << "Wrong index" << endl;
    }
    return intarray[index];
}

IntVector::IntVector(const IntVector& obj){
    array_size = obj.array_size;
    array_capacity = obj.array_capacity;
    intarray = new int[array_capacity];
    for(int i=0;i<array_size;i++){
        intarray[i] = obj.intarray[i];
    }
}

IntVector& IntVector::operator=(const IntVector& obj){
    //solution for assignVector = assignVector
    if(this == &obj){
        return *this;
    }

    array_capacity = obj.array_capacity;
    array_size = obj.array_size;
    delete[] intarray; //Deleting the intarray inside, this time the assignVector's array because there can be a memory beforehand
    intarray = nullptr;
    intarray = new int[array_capacity];
    for(int i=0;i<array_size;i++){
        intarray[i] = obj.intarray[i];
    }
    return *this; //returning the object
}

IntVector::~IntVector(){ //To take control of the dynamic array made in the class.
    delete[] intarray;
    intarray = nullptr;
}

int main(){
    IntVector myVector;
    for(int i=0;i<5;i++){
        myVector.push_back(i);
    }
    IntVector newVector = myVector;
    //(1) With default copy ctor
    //Without supplementary copy constructor, the default constructor makes newVector's intarray to point the same memory with the myVector
    //So every implementation of each IntVector effects the same array (deep copy)
    //(2) With customized copy ctor
    //In the copy constructor we allocate a new array by new int[array_capacity] and copied the contents
    //Now each IntVector is having different arrays with same contents after the copy ctor

    IntVector assignVector;
    assignVector = myVector;
    //(1) With default copy assignment
    //It has same problem with the default copy constructor
    //(2) Use the customized copy assignment
    
    assignVector = assignVector;
    //If we do this, because of delete[] line in the copy assignment, the assignVector deletes the intarray so it has nothing to copy instead
    //Which will lead to allocate any random numbers into the array

    for(int i=0;i<myVector.size();i++){
        myVector[i] *= 2;
    }
    for(int i=0;i<newVector.size();i++){
        newVector[i] *= 10;
    }
    for(int i=0;i<assignVector.size();i++){
        assignVector[i] *= 10;
    }

    cout <<"Original" << endl;
    for(int i=0;i<myVector.size();i++){
        cout << myVector[i] << endl;
    }
    cout << endl;
    cout <<"New" << endl;
    for(int i=0;i<newVector.size();i++){
        cout << newVector.at(i) << endl;
    }
    cout << endl;
    cout <<"Assign" << endl;
    for(int i=0;i<assignVector.size();i++){
        cout << assignVector.at(i) << endl;
    }

    return 0;
}