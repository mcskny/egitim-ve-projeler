#include <iostream>

using namespace std;

int main() {
    /*
     Mantıksal operatörler:
     &&  ve    (iki koşul da doğruysa true)
     ||  veya  (koşullardan en az biri doğruysa true)
     !   değil (koşulun tersini alır)
     */
    string sys_username = "mustafa_murat";
    string sys_password = "123456";

    string username;
    string password;

    cout << "Kullanıcı Adınızı Girin:";

    cin >> username;

    cout << "Parola:";

    cin >> password;

    if (sys_username == username && sys_password == password) {
        cout << "Hoşgeldiniz" << endl;

    }
    else if (sys_username != username && sys_password == password) {
        cout << "Kullanıcı Adı Hatalı...";

    }
    else if (sys_username == username && sys_password != password) {
            cout << "Parola Hatalı...";

    }
    else {
        cout << "Kullanıcı Adı ve Parola Hatalı..." << endl;

    }

    return 0;
}
