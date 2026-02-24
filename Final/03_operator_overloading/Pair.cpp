#include <iostream>
#include <string>

using std::cout;
using std::endl;
using std::string;

template<class T>
class Pair{
    public:
        Pair() {}
        Pair(T firstVal, T secondVal);
        void setFirst(T firstVal){
            first = firstVal;
        }
        void setSecond(T secondVal){
            second = secondVal;
        }
        T getFirst(){
            return first;
        }
        T getSecond(){
            return second;
        }
        void print();
        ~Pair();

    private:
        T first;
        T second;
};

template<class T>
Pair<T>::Pair(T firstVal, T secondVal){
    first = firstVal;
    second = secondVal;
}

template<class T>
Pair<T>::~Pair(){

}

template<class T>
void Pair<T>::print(){
    cout << "General print function" << endl;
}

template<> //Function specified to certain types
void Pair<int>::print(){
    cout <<"Integer specific function" << endl;
}

int main(){
    Pair<int> myPair(2,3);
    myPair.print();

    Pair<string> stringPair("A","B");
    stringPair.print();
    return 0;
}