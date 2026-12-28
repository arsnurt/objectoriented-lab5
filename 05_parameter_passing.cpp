#include <iostream>

struct Base {
    Base() { std::cout << "Base()\n"; }
    explicit Base(Base*) { std::cout << "Base(Base*)\n"; }
    Base(Base&) { std::cout << "Base(Base&)\n"; }
    virtual ~Base() { std::cout << "~Base()\n"; }

    virtual void show() const { std::cout << "Base::show\n"; }
};

struct Desc : Base {
    Desc() { std::cout << "Desc()\n"; }
    explicit Desc(Desc* obj) : Base(obj) {
        std::cout << "Desc(Desc*)\n";
    }
    Desc(Desc& obj) : Base(obj) {
        std::cout << "Desc(Desc&)\n";
    }
    ~Desc() override { std::cout << "~Desc()\n"; }

    void show() const override { std::cout << "Desc::show\n"; }
};

void printDescCheck(Base* obj) {
    std::cout << "dynamic_cast<Desc*>: "
              << (dynamic_cast<Desc*>(obj) != nullptr ? "success" : "failed")
              << '\n';
}

void func1(Base obj) {
    std::cout << "func1(Base)\n";
    obj.show();
    printDescCheck(&obj);
}

void func2(Base* obj) {
    std::cout << "func2(Base*)\n";
    if (obj != nullptr) {
        obj->show();
    }
    printDescCheck(obj);
}

void func3(Base& obj) {
    std::cout << "func3(Base&)\n";
    obj.show();
    printDescCheck(&obj);
}

int main() {
    Base base;
    Desc child;

    std::cout << "\nPass Base:\n";
    func1(base);
    func2(&base);
    func3(base);

    std::cout << "\nPass Desc:\n";
    func1(child);
    func2(&child);
    func3(child);
    
    std::cout << "\nConstruct Desc from pointer:\n";
    {
        Desc fromPointer(&child);
    }

    std::cout << "\nCopy-construct Desc from reference:\n";
    {
        Desc fromReference(child);
    }

    std::cout << "\nLeaving main:\n";
}
