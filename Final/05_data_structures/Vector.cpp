#include <iostream>
#include <string>

using std::cout;
using std::cin;
using std::endl;
using std::string;
using std::ostream;
using std::istream;

template<class T>
class vec{
    public:
        vec():array(new T[2]),size(0),capacity(2) {}
        //vec(T initial);
        void pushback(T item);
        T at(int index);
        T& operator[](int index);

        int getSize(){
            return size;
        }
        int getCapacity(){
            return capacity;
        }
        T* getArray(){
            return array;
        }
        //big three
        vec(const vec& obj);
        const vec& operator=(const vec& obj);
        ~vec();

        //cout overloading
        template<class U>
        friend ostream& operator<<(ostream& output, const vec<U>& obj);
        
        template<class U>
        friend istream& operator>>(istream& input, vec<U>& obj);

    private:
        T* array;
        int size;
        int capacity;
};

/*template<class T>
vec<T>::vec(T initial){
    size = 0;
    capacity = 2;
    array = new T[capacity];
    array[0] = initial;
    size++;
}*/

template<class T>
void vec<T>::pushback(T item){
    array[size++] = item;
    if(size>=capacity){
        capacity *= 2;
        T* tmp = new T[capacity];
        for(int i=0;i<size;i++){
            tmp[i] = array[i];
        }
        delete[] array;
        array = tmp;
    }
}

template<class T>
T vec<T>::at(int index){ //Better implementation must be existing
    if(index >= size || index < 0){
        cout << "Wrong index" << endl;
    }
    return array[index];
}

template<class T>
T& vec<T>::operator[](int index){
    return at(index);
}

//*************************************************//
//Assigning the vector class as the parameter instead of vec A, vec<T> A should be used

//*************************************************//

template<class T>
vec<T>::vec(const vec<T>& obj){
    size = obj.size;
    capacity = obj.capacity;
    array = new T[capacity];
    for(int i=0;i<size;i++){
        array[i] = obj.array[i];
    }
}

template<class T>
const vec<T>& vec<T>::operator=(const vec<T>& obj){
    if(this == &obj){
        return *this;
    }
    delete[] array;
    size = obj.size;
    capacity = obj.capacity;
    array = new T[capacity];
    for(int i=0;i<size;i++){
        array[i] = obj.array[i];
    }
    return *this;
}

template<class T>
vec<T>::~vec(){
    delete[] array;
    array = nullptr;
}

template<class T>
ostream& operator<<(ostream& output, const vec<T>& obj){
    for(int i=0;i<obj.size;i++){
        output<< obj.array[i] <<" ";
    }
    return output;
}

template<class T>
istream& operator>>(istream& input,vec<T>& obj){
    T item;
    input >> item;
    obj.pushback(item);
    return input;
}

int main(){
    vec<int> intvec;
    for(int i=0;i<10;i++){
        intvec.pushback(i*5);
    }
    cout << intvec << endl;

    int time;
    cout << "How many times do you want to input" << endl;
    cin >> time;
    for(int i=0;i<time;i++){
        cin >> intvec;
    }
    cout << intvec << endl;
    return 0;
}