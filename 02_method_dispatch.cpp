#include <iostream>

struct Base {
    void show() const { std::cout << "Base::show\n"; }
};

struct Desc : Base {
    void show() const { std::cout << "Desc::show\n"; }
};

int main() {
    Desc d;
    Desc* asDesc = &d;
    Base* asBase = &d;

    asDesc->show();
    asBase->show();
}
