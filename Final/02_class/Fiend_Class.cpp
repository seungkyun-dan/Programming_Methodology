#include <iostream>

using namespace std;

//The Friend relationship can also used in classes

//Both member functions in class A1, B1 can access each others private members
class B1;
class A1{
    friend B1;
};
class B1{
    friend A1;
};


//Only A2 can access the private member of B2
class A2{
};
class B2{
    friend A2;
};

class PigeonNest; //We should declare first because class PigeonNest is used in the class Cuckoo 

class Cuckoo{
    public:
        Cuckoo():age(1) {}
        void kick(PigeonNest& nest);
        /*{
            nest.eggs--;
            cout <<"Now there are " << nest.get_num_eggs() <<" eggs in the nest" << endl;
        }*/ //This is invalid due to the class function of PigeonNest is not determined yet
        private:
        int age;
};

class PigeonNest{
    friend class Cuckoo; //Now Cuckoo can access the private members of PigeonNest
    public:
        PigeonNest(int num_eggs):eggs(num_eggs) {}
        int get_num_eggs(){
            return eggs;
        }
    private:
        int eggs;
};

void Cuckoo::kick(PigeonNest& nest){
    nest.eggs--;
    cout << age << " years old Cuckoo kicked an egg!!" << endl;
    cout <<"Now there are " << nest.get_num_eggs() <<" eggs in the nest" << endl;
}

int main(){
    PigeonNest nest(10);
    cout << "In the initial state there are " <<nest.get_num_eggs() << " of eggs in the nest" << endl;
    Cuckoo birdie;
    for(int i=0;i<5;i++){
        birdie.kick(nest);
    }
    return 0;
}