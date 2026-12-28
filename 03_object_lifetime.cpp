#include <iostream>

struct Base {
    Base() { std::cout << "Base()\n"; }
    ~Base() { std::cout << "~Base()\n"; }
};

struct Desc : Base {
    Desc() { std::cout << "Desc()\n"; }
    ~Desc() { std::cout << "~Desc()\n"; }
};

int main() {
    std::cout << "enter\n";
    {
        Desc d;
    }
    std::cout << "leave\n";
}
