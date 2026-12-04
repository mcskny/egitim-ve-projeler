#include <iostream>
using namespace std;

struct Address {

    string cityName;

    int No;
};


struct Employee {
    int id;
    string name;
    string department;
    Address address;

};


int main() {



    Employee employee;

    employee.id =12;
    employee.name ="Mustafa Murat";
    employee.department = "Bilişim";

    //employee.address = {"Ankara",5};
    employee.address.cityName = "Ankara";
    employee.address.No = 5;

    cout << "Şehir: " << employee.address.cityName << endl;
    cout << "No: " << employee.address.No << endl;

    return 0;
}
