#include <iostream>
using namespace std;
class Employee {
private:
    string name;
    int age;
    int salary;
public:
    Employee(string name,int age,int salary){
        this->name = name;
        this->age = age;
        this->salary = salary;
    }
    friend void showInfos(Employee employee);
    friend class Manager;

};

class Manager {
public:
    void showSalary(Employee employee) {
        cout << employee.name << " maaşı: " << employee.salary << endl;
    }
};

void showInfos(Employee employee) {
    cout << employee.name << " " << employee.age << " " << employee.salary << endl;

}
int main() {

    Employee employee("Mustafa Murat",25,3000);

    showInfos(employee);

    Manager manager;
    manager.showSalary(employee);

    return 0;
}
