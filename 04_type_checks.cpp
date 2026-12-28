#include <iostream>

struct Base {
    virtual ~Base() = default;
    virtual std::string classname() const { return "Base"; }
    virtual bool isA(const std::string& name) const {
        return name == "Base";
    }

};

struct Desc : Base {
    void extra() const { std::cout << "Desc::extra()\n"; }
    std::string classname() const override { return "Desc"; }
    bool isA(const std::string& name) const override {
        return name == "Desc" || Base::isA(name);
    }
};

struct Leaf : Desc {
    std::string classname() const override { return "Leaf"; }
    bool isA(const std::string& name) const override {
        return name == "Leaf" || Desc::isA(name);
    }
};

void tryExtra(Base* object) {
    if (Desc* child = dynamic_cast<Desc*>(object)) {
        child->extra();
    } else {
        std::cout << "Cannot cast to Desc\n";
    }
}

void tryExtraManually(Base* object) {
    if (object == nullptr || !object->isA("Desc")) {
        std::cout << "Manual check: cannot cast to Desc\n";
        return;
    }

    static_cast<Desc*>(object)->extra();
}

int main() {
    Desc child;
    Base parent;

    tryExtra(&child);
    tryExtra(&parent);

    Leaf leaf;
    Base* p = &leaf;

    std::cout << std::boolalpha;
    std::cout << "classname(): " << p->classname() << '\n';
    std::cout << "classname() == Desc: " << (p->classname() == "Desc") << '\n';
    std::cout << "Can cast to Desc: " << (dynamic_cast<Desc*>(p) != nullptr) << '\n';

    std::cout << "isA(Leaf): " << p->isA("Leaf") << '\n';
    std::cout << "isA(Desc): " << p->isA("Desc") << '\n';
    std::cout << "isA(Base): " << p->isA("Base") << '\n';
    std::cout << "isA(Other): " << p->isA("Other") << '\n';

    std::cout << "Manual checks:\n";
    tryExtraManually(&leaf);
    tryExtraManually(&parent);
}
