#include <iostream>

struct Base {
    virtual ~Base() = default;
    virtual std::string classname() const { return "Base"; }
};

struct Desc : Base {
    void extra() const { std::cout << "Desc::extra()\n"; }
    std::string classname() const override { return "Desc"; }
};

struct Leaf : Desc {
    std::string classname() const override { return "Leaf"; }
};

void tryExtra(Base* object) {
    if (Desc* child = dynamic_cast<Desc*>(object)) {
        child->extra();
    } else {
        std::cout << "Cannot cast to Desc\n";
    }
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

}
