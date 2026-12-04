#include <iostream>
using namespace std;

class Test {

public:
    int a;
    Test(int a){
        this->a = a;
    }
    void show() const {
        cout << "a: " << a << endl;
    }

};

int main() {

    const Test test1(10);

    cout << test1.a << endl;

    test1.show();

    return 0;
}
