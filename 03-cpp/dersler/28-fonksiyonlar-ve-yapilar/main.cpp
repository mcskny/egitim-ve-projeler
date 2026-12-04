#include <iostream>
using namespace std;

struct Employee {
    int id;
    string name;
    string department;


};
void show(Employee* employee) {

    cout << "Id: " << employee->id << endl;
    cout << "İsim: " << employee->name << endl;
    cout << "Departman: " << employee->department << endl;
}

void showEmployee(Employee employee) {

    employee.id = 30;

    cout << "Id: " << employee.id << endl;
    cout << "İsim: " << employee.name << endl;
    cout << "Departman: " << employee.department << endl;

}


int main() {

    Employee employee1 = {12,"Mustafa Murat Coşkun","Bilişim"};

    showEmployee(employee1);

    show(&employee1);


    return 0;
}
