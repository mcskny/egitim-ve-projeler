#include<iostream>

using namespace std;

class Employee{
private:
    string name;
    int id;
    int salary;

public:
    void setName(string name1) {
        name = name1;

    }
    string getName() {
        return name;
    }
};

int main(){

    Employee employee;

    employee.setName("Mustafa Murat");

    cout << employee.getName() << endl;

    return 0;

}
