#include<iostream>

using namespace std;

class Employee{

private:
    string name;
    int age = 0;

public:


    void setAge(int yas) {
        if (yas < 0) {
            cout << "Böyle bir değer veremezsiniz..." << endl;
        }
        else {
            age = yas;
        }

    }
    int getAge() {
        return age;
    }

    void setName(string isim) {
        name = isim;

    }
    string getName() {
        return name;
    }
};

int main(){

    Employee employee;



    employee.setName("Mustafa Murat");
    employee.setAge(-4);

    cout << employee.getName() << endl;
    cout << employee.getAge() << endl;


    return 0;

}
