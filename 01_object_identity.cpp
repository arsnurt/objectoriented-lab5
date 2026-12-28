#include <iostream>

struct Base {
    int value = 1;
};

struct Desc : Base {};

int main() {
    Desc d;
    Base copy = d;
    Base* p = &d;

    p->value = 7;

    std::cout << "d.value = " << d.value << '\n';
    std::cout << "copy.value = " << copy.value << '\n';
}
