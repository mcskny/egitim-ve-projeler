#include <iostream>

using namespace std;

int main() {
    string password =  "yazilimbilimi";

    string input;
    cout << "Lütfen parolanızı girin:";

    cin >> input;

    if (password == input) {
        cout << "Parolanızı Doğru Girdiniz...";
    }
    else {
        cout << "Parolanızı Yanlış Girdiniz...";
    }
    return 0;
}
