#include <iostream>
#include <iomanip> // enable to modify the print type inside the cout line(not using cout.setf)
#include <fstream>

using namespace std;
//In case of cout.setf function, it only effects the very next cout

int main(){
    printf("my addr is %x\n",65535); //x denotes hexa decimals (16 0~9,ABCDEF)
    //cout.setf(option1, option2)
    cout.setf(std::ios::hex,std::ios::basefield);
    cout << "my addr in hexa decimal is " << 65535 << endl;
    cout.setf(std::ios::oct,std::ios::basefield);
    cout << "my addr in octagonal is " << 65535 << endl;

    cout.setf(std::ios::scientific,std::ios::floatfield);
    float i = 0.0293148951;
    int j = 40; //It is for float type but integer is also allowed. but the output is 50 <- IDK
    cout << "The scientific representation: " << i <<" " << j <<endl; //i is showing 8 decimal points
    cout << "The fixed representation: " <<std::fixed << i << endl; // Show only 6 decimal points

    //Using IOMANIP and setf.(alignment)
    // Example of alignment -> cout.setf(std::ios::left, std::ios::adjustfield);
    cout << std::setfill('.') << std::setw(20) << "Flour" << endl; //In the default Flour is printed at last
    cout << std::left << std::setfill('.') << std::setw(20) << "Flour" << endl;
    //Other expression
    cout.setf(std::ios::internal,std::ios::adjustfield);
    cout << std::setw(20) << "Flour" << endl;

    //cout.setf(option1)
    cout.setf(std::ios::boolalpha);
    bool a = 1;
    cout<<"Showing boolean 1 as true: " << a << endl; //It transform a=1 into true only if a is bollean type variable

// ====================================================== Need to clarify the range of setf's working scope, and using the IO right away in the cout line
    cout.setf(std::ios::showbase);
    int b = 532;
    cout << "Showing the base of integer b: " << b << endl; // base mean the expression (i.e decimal, hexa)
    cout.setf(std::ios::hex,std::ios::basefield);
    cout << "Showing the base of integer b(hexa): " << b << endl;
    
    cout.setf(std::ios::showpoint);
    cout << "Showing the points below 0: " << b << endl;

    cout.setf(std::ios::showpos);
    cout << "Showing the + sign: " << b << endl;


// ====================================================== Need to clarify the functions in_stream, out_stream difference
    //Opening files
    //To write on the file using the terminal
    std::ofstream out_stream("pmfile1.txt"); //out_stream is name of variable, pmfile1.txt is name of file
    out_stream << "3 4 5 1 2 3 "<< endl;
    out_stream.close();
    // Now file pmfile1.txt is made with 3 4 5 1 2 3 in it.
    
    //To write on the terminal written on file.
    std::ifstream in_stream("pmfile2.txt"); //open the pmfile1.txt
    int a;
    //The first integer written on file is 3
    in_stream >> a;
    cout << "first integer: " << a << endl; // 3 is printed
    //The next integer written on file is 4
    in_stream >> a;
    cout << "second integer: " << a << endl;// 4 is printed
    in_stream.close();

    std::ifstream in_stream("pmfile.txt");
    int a;
    while(in_stream >> a){ // Return true if there is remaining integer on file
        cout << "the number is: "<<a<<endl;
    }
    in_stream.close();

    return 0;
}