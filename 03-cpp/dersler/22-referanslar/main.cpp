#include <iostream>
using namespace std;


int main() {

    int a = 10;

    int *ptr;

    ptr = &a;

    cout << *ptr << endl;

    int &ref = a;

    ref = 20;

    cout << a << endl;



    return 0;
}
