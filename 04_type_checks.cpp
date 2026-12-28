#include <iostream>

struct Base {
    virtual ~Base() = default;
};

struct Desc : Base {
    void extra() const { std::cout << "Desc::extra()\n"; }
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
}
