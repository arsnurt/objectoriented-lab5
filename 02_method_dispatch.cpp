#include <iostream>

struct Base {
    void show() const { std::cout << "Base::show\n"; }
    virtual void showVirtual() const { std::cout << "Base::showVirtual\n"; }
    void run() const {
        show();
        showVirtual();
    }
};

struct Desc : Base {
    void show() const { std::cout << "Desc::show\n"; }
    void showVirtual() const override { std::cout << "Desc::showVirtual\n"; }
};

int main() {
    Desc d;
    Desc* asDesc = &d;
    Base* asBase = &d;

    std::cout << "Non-virtual calls:\n";
    asDesc->show();
    asBase->show();

    std::cout << "Virtual calls:\n";
    asDesc->showVirtual();
    asBase->showVirtual();
    std::cout << "Calls inside Base::run:\n";
    d.run();
}
