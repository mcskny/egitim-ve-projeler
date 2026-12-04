#include<iostream>

using namespace std;

class Employee{
public:

    string *s;
    int *i;


    Employee(string str,int ivalue){
        s = new string;

        i = new int;

        *s = str;
        *i = ivalue;

    }
    void show(){
        cout << "String Değer: " << *s << " " << "Int Değer: " << *i << endl;
    }
    ~Employee(){
        delete s;
        delete i;
        cout << "Destructor çağrıldı" << endl;
    }

};

int main(){

    Employee emp("Mustafa Murat",25);

    emp.show();

    return 0;

}
