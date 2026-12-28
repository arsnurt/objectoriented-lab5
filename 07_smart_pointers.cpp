#include <iostream>
#include <memory>

struct Trace {
    const char* name;

    explicit Trace(const char* label) : name(label) {
        std::cout << "create " << name << '\n';
    }

    ~Trace() {
        std::cout << "destroy " << name << '\n';
    }
};

int main() {
    Trace* raw = new Trace("raw");

    {
        auto owner = std::make_unique<Trace>("managed");
        std::cout << "inside\n";
    }

    std::cout << "outside\n";
    delete raw;
}
