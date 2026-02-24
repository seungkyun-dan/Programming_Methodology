#include <iostream>
#include <vector>

using std::cout;
using std::cin;
using std::endl;
using std::vector;

//Static variables and vectors

class Server{
    public:
    Server();
    Server(char name, int i);
    //NonStatic functions can use static variables inside the function
    void serve();
    //Static member functions can only access the static variable
    //It can also only call the static functions inside.
    char getServerName();
    static void charge(int inputPower);
    static int getRemainingPower();

    private:
    char Server_name;
    int abc;
    static int powerLeft;
    static int timesA;
    static int timesB;
};

//Initialization of static variable
//This is available only for static member variable
//Must be initialized outside of class definition only once
int Server::powerLeft = 10;
//For the following static int we cannot access in the main func.
//Obvious because it is the private variable.
int Server::timesA = 0;
int Server::timesB = 0;

Server::Server() {}

Server::Server(char name, int i){
    Server_name = name;
    abc = i;
}

int Server::getRemainingPower(){
    return powerLeft;
    // Server_name = 'c';
    //It will cause error because static function can only access static variable
}

void Server::charge(int inputPower){
    powerLeft += inputPower;
}

void Server::serve(){
    powerLeft--;
    //Non static function can access static variable
    cout << "Server" <<Server_name <<"is serving" <<endl;
}

char Server::getServerName(){
    return Server_name;
}

int main(){
   /* Server serverA('A'), serverB('B');
    int A_indicator = 0;
    do{
        int indicator = rand()%2;
        if(indicator == 1){
            serverA.serve();
            A_indicator ++;
        }
        else{
            serverB.serve();
        }
        if(A_indicator > 5){
            Server::charge(5);
            A_indicator = 0;
        }
    }while(Server::getRemainingPower() > 0);
    //Can be called like this because it is Static function
    //Also works for serverA.getReaminingPower() because the static variable powerLeft is shared.

    cout << "Out of power. Need to recharge ... " << endl;
*/
    //Vector is similar to array but 
    //During execution the size can be changed(unlike array) and it can use class types
    
    //vector<int> vint;
    //Any type can be plugged in to Base_Type (this time it is integer)
    vector<Server> vserver = {Server('A',1)};
    //Calls a class default constructor -> This time empty object is created
    vserver.push_back(Server('X', 1)); // Add new element X to vserver[0]
    vserver.push_back(Server('Y',2));
    vserver.push_back(Server('Z',4));
    vserver.push_back(Server('W',5));

    vserver[2] = Server('N',0);
    //It is used to change the element of vector only when the corresponding vector is existing
    //vserver[10] = 'N'; will cause some warning 
    
    cout << "The size of vector vserver is " << vserver.size() << endl;
    cout << "The component of vector 0 index: ";
    cout << vserver[2].getServerName() << endl;


    return 0;
}