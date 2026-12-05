#include<iostream>

using namespace std;

class Employee{

private:
    string name;
    int salary;
    int id;

public:

    Employee(string name,int salary,int id) {

        this->name = name;
        this->salary = salary;
        this->id = id;
    }
    void setSalary(int salary) {
        this->salary = salary;
    }
    int getSalary(){
        return salary;
    }


    void setName(string name) {
        this->name = name;
    }
    string getName() {
        return name;
    }
    void showInfos(){
        cout << "İsim: " << name << endl;
        cout << "Maaş: " << salary << endl;
        cout << "Id: " << id << endl;
    }
};

int main(){

    Employee employee("Mustafa Murat",3000,12);

    employee.showInfos();



    return 0;

}
