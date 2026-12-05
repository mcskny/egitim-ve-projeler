#include<iostream>

using namespace std;

class Employee{
public:

    Employee(){
        cout << "Constructor Çağrıldı " << endl;
    }

    ~Employee(){
        cout << "Destructor çağrıldı" << endl;
    }

};

int main(){

    Employee *emp = new Employee();

    delete emp;

    return 0;

}
