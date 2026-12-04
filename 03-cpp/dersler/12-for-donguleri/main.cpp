#include <iostream>
using namespace std;

int main() {
    int sayi;

    cout << "Sayı :";

    cin >> sayi;
    // 5! = 5 4 3 2 1

    int faktoriyel = 1;

    for (int i = 1 ; i <= sayi ; i++){
        faktoriyel *= i;


    }
    cout << "Faktöriyel : " << faktoriyel << endl;

    return 0;
}
