#include <iostream>
using namespace std;

int main() {

    string array[] =  {"Mustafa","Murat","Coşkun"};


    string *ptr = array;

    cout << ptr + 1 << endl;
    cout << *(ptr + 1) << endl;

    cout << ptr[1] << endl;

    cout << array[2] << endl;


    return 0;
}
