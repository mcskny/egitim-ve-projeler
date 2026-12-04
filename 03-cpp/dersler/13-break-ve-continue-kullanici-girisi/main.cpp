#include <iostream>
using namespace std;

int main() {
    for (int i = 0; i < 10; i++) {
        if (i == 3) {
            break;
        }
        cout << "i : " << i << endl;
    }

    for (int i = 0; i < 10; i++) {
        if (i == 3 || i == 5) {
            continue;
        }
        cout << "i : " << i << endl;
    }

    string sys_username = "mustafa_murat";
    string sys_password = "123456";

    string username;
    string password;

    while (true) {
        cout << "Kullanıcı Adı:";
        cin >> username;
        cout << "Parola:";
        cin >> password;

        if (username == sys_username && password == sys_password) {
            cout << "Hoşgeldiniz, " << username << endl;
            break;
        }
        else if (username != sys_username && password == sys_password){
            cout << "Kullanıcı Adı Hatalı" << endl;
        }
        else if (username == sys_username && password != sys_password){
                cout << "Parola Hatalı" << endl;
        }
        else {
            cout << "Kullanıcı Adı ve Parola Hatalı" << endl;
        }

    }

    return 0;
}
