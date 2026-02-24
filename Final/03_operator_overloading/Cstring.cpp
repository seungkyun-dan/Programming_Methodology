#include <iostream>
#include <cstring>
#include <string>

using namespace std;

int main(){
    //Older C implemented strings by array of char
    //A special character '\0'(null character) marks the end
    char s[10] = "An Apple"; //It contains space and \0 so the total character is 9 (until s[8]) s[9] is unknown
    char r[10] = {'A','n',' ','A','p','p','l','e','\0'}; //Without the final null char, the compiler will print endless
    char q[] = "abc"; //Automatically makes the array size of 4 (including \0)
    //Can be modified like q[0] = 'z'
    char* p = "abc"; //The difference is that by q[] it is creating constant string
    //It can't modify, abc is a constant string
    //q = "Hello"; -> Illegal, it means creating Hello string and assigning to q but q is constant pointer(array)
    //p="Hello"; //Assignment with pointer is legal, now the pointer is pointing to other constant string

    //char q[] can modify the element but it can't change its pointing memory. 
    //And const char q[] can't modify the element nor change the pointing place. 
    //And the char*q can change where it points but can't modify the element

    char hello1[10] = "hello";
    char hello2[10] = "hello";
    if(hello1 == hello2){
        cout << "same" << endl;
    }
    else{
        cout << "diff" << endl;
    }
    //Diff is printed because == only compares pointer. hello1 and hello2 has the same contents but they are assigned memmory each
    //So different pointer with same contents

    char* phello1 = "hello";
    char* phello2 = "hello"; //Compiler know the phello1 is pointing at hello string and it is constant so it just make phello2 point at the same memmory
    if(phello1 == phello2){
        cout << "same" << endl;
    }
    else{
        cout << "diff" << endl;
    }
    //Same is printed

    //Right way to compare C-string
    if(strcmp(hello1, hello2) == 0){ //It returns 0 when two strings are same
        cout << "same from strcmp" << endl;
    }
    else{
        cout << "differ from strcmp" << endl;
    }
    strcpy(hello1, "Hi"); //It copys including \0
    cout << hello1 << endl;
    strncpy(hello2, "Hi", 2); //It copys only first two char so now hello2 contains Hillo\0
    cout << hello2 << endl;
    strncpy(hello2, "Hi", 3); //Now the hello2 will be printed as Hi because it copied the null character from C-string "Hi"
    cout << hello2 << endl;

    char u[10];
    cout << u << endl; //This prints @ (unknown, I guess)

    strncpy(u,"hello",3);
    cout << u << endl; //Since the u doesn't have the \0, it can print hel and extra unknowns

    // TEST!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
    // cin in cstring

    //How char[] behaves with cin
    char input[10];
    cin >> input;
    cout << input << endl;
    //It separates the inputs by a whitespace(space, tab, enter) -> if i put <asdf a> in the string <asdf> will be assigned only
    //It automatically adds null character at the end.
    //If we put more than 9 characters(we should consider the place for null character), it overflows. Might cause problem

    

    //cin.getline
    //cin.ignore(); //If i don't put this line and uses the space to end of the input above it includes spacebar to input1
    //But it i end the input cin with \n it doesn't include 
    char input1[10];
    cin.getline(input1,10); //Reads up to 9 characters and adds '\0'
    //Although inputting more than 9 characters, the getline prevents from getting more inputs.
    //Ends reading when "new line is started(enter key)", Keep reads although space is entered
    cout << input1 << endl;

    //cin.ignore(); //it is unneeded because if the input ends with \n it automatically ignores it. if i put it it will ignore the first input
    //so if i input asdf following code will output s d f
    cout << "Take a break " << endl;
    //cin.get()
    char a;
    char b;
    char c;
    //It gets one character including space and enter which means if input A B, a gets A, b gets space, c gets B
    cin.get(a);
    cin.get(b);
    cin.get(c);
    cout << a << " " << b << " " << c <<endl;

    // In total, If I take an input of <<asdf asd asd (enter) a d>>
    //The output is asdf // asd asd // a (empty) d


    //String
    //We can assign compare and add the string
    std::string s1,s2,s3;
    s1 = "ABC";
    s2 = "DEF";
    s3 = s1+s2; // Concatenation: ABCDEF
    cout << s3 << endl;

    s3 = "Hello mom!"; //Assignment: RHS is C-string and s3 is string, it automatically converts into string using copy assignment operator
    cout << s3 << endl;
    //String ctor
    string phrase; //Calls default ctor
    string noun("ants"); //Initialize the argument(C-string) and initialize the object with corresponding string (type conversion)
    //std::string(const char* cstr) 
    phrase = "I love " + noun + " and " + noun;  //c-string + string + c-string + string
    cout << phrase << endl;
    for(int i=0 ; i < phrase.length() ; i++){
        cout << phrase[i];
        phrase[i] = '-';
    }
    cout << endl;
    cout << phrase << endl;

    char aCString[] = "This is C-string";
    string stringVariable;
    //Legal
    stringVariable = aCString;
    strcpy(aCString,stringVariable.c_str());
    //stringVariable.c_str() returns the const char* that points the char data which is constant of c-string
    //Since it is const, we can't use char* to modify the string. If we change the string itself the pointer lost its way
    //The constant character array memory that the pointer is pointing, obviously contains the null character in the end

    //Illegal
    //aCString = stringVariable;
    //strCpy(aCString,stringVariable); //C-string doesn't know about string type
    //aCString = stringVariable.c_str(); //Since the aCSstring is declared as char[], it cannot be assigned.
    //and c_str returns the pointer, we cannot assign pointer to array(although it behaves like one), array can't change where it is pointing
    //also, char[] can modify the string memory. -> Compiler classifies it as illegal to prevent the bad situation.
    //Even if we assigned it the c_str() returns const char* but assigning aCString, it can modify the contents -> very dangerous
    
    return 0;
}