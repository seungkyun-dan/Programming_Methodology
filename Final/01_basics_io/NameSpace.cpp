#include <iostream>

using namespace std;

namespace Movie{
    void cut(){
        cout << "The scene is complete" << endl;
    }
    namespace Horror{
        void cut(){
            cout << "I will cut your head!" << endl;
        }
    }
}

namespace Barber{
    void cut(){
        cout << "Your hair is done" << endl;
    }
}

int main(){
    Movie::cut(); // Indicating that we will use the cut function in the Move namespace
    Barber::cut();

    {
        using namespace Movie; //The statement lasts only inside the scope
        cut(); // implement the cut function in namespace Movie
    }

    //cut() --> Compile error due to ambiguity // More than one instance of overload function cut matches the list

    Movie::Horror::cut();
    //Global namespace
    //use the function right away or
    //::function name();

    return 0;
}

// We can use unnamed namespace a namespace without name like Movie or Barber
//But it can only be used in the same translation unit. Such as gotham.h and gotham.cpp