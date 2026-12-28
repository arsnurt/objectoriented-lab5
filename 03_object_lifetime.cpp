#include <iostream>

struct Base {
    Base() { std::cout << "Base()\n"; }
    virtual ~Base() { std::cout << "~Base()\n"; }
};

struct Desc : Base {
    Desc() { std::cout << "Desc()\n"; }
    ~Desc() override { std::cout << "~Desc()\n"; }
};

int main() {
    std::cout << "enter\n";
    {
        Desc d;
    }
    std::cout << "leave\n";
    std::cout << "create dynamic Desc\n";
    Base* p = new Desc;

    std::cout << "delete through Base*\n";
    delete p;

}
