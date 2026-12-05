#include <iostream>
using namespace std;

int main() {

    int *ptr = new int;

    *ptr = 5;

    cout << "Dinamik bellekteki değer: " << *ptr << endl;

    delete ptr;


    /*int *ptr;

    int a[] = {1,2,3,4,5};

    ptr = a;

    cout << ptr[1] << endl;*/

    return 0;
}
