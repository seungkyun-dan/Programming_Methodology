#include <iostream>

using namespace std;

//sword.h
//Example of include gaurds
//#ifndef SWORD_H_ -> Every time sword.h is referenced, if the sowrd.h is not defined beforehand, go to next line 
                                                        //OR if it is defined already go to last line of sword.h
//#define SWORD_H_
class Sword{
    public:
        void attack();
};
//#endif

//sword.cpp
//#include "sword.h"
void Sword::attack(){
    cout << "Slash!" << endl;
}

//shield.h
class Shield{
    public:
        void defend();
};

//shield.cpp
void Shield::defend(){
    cout << "Clang! " << endl;
}

//knight.h
//#include "sword.h"
//#include "shield.h" -> In order to make that compiler can reference the sword class and shield class
class Knight{
    public:
        Knight(Shield newShield, Sword newSwor);
        void act();

    private:
        Sword inven_sword;
        Shield inven_shield;
};

//knight.cpp
//#include knight.h
Knight::Knight(Shield newShield, Sword newSword): inven_sword(newSword), inven_shield(newShield) {}

void Knight::act(){
    cout << "The kinght uses the items: " << endl;
    inven_sword.attack();
    inven_shield.defend();
}

//main.cpp
//#include "sword.h"
//#include "shield.h"
//#include "kinght.h" --> in this line the sword and shield class is redefined which leads to compiler error
// As a  Naive solution we can omit the first two include line(sword, shield)
// But in case if we use another class that contains sword.h and shield.h redeclaration is inevitable
// --> Modify the sword.h and shield.h using Include Gaurds
int main(){
    Sword sword;
    Shield shield;
    Knight knight(shield,sword);
    knight.act();

    return 0;
}