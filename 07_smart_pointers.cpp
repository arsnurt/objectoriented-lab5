#include <iostream>
#include <memory>
#include <utility>

struct Trace {
    const char* name;

    explicit Trace(const char* label) : name(label) {
        std::cout << "create " << name << '\n';
    }

    ~Trace() {
        std::cout << "destroy " << name << '\n';
    }
};

std::unique_ptr<Trace> makeUniqueTrace() {
    auto owner = std::make_unique<Trace>("unique");
    std::cout << "return from makeUniqueTrace\n";
    return owner;
}

void observeTrace(const Trace& object) {
    std::cout << "observe " << object.name << '\n';
}

void consumeUnique(std::unique_ptr<Trace> owner) {
    if (owner) {
        std::cout << "consume " << owner->name << '\n';
    }
}

std::shared_ptr<Trace> makeSharedTrace() {
    return std::make_shared<Trace>("shared");
}

void reportShared(std::shared_ptr<Trace> owner) {
    std::cout << "owners inside reportShared: " << owner.use_count() << '\n';
}

int main() {
    Trace* raw = new Trace("raw");

    {
        auto owner = std::make_unique<Trace>("managed");
        std::cout << "inside\n";
    }

    std::cout << "outside\n";
    delete raw;
    std::cout << "\nTransfer unique ownership:\n";
    auto owner = makeUniqueTrace();
    observeTrace(*owner);
    consumeUnique(std::move(owner));
    std::cout << "owner is empty: " << std::boolalpha << !owner << '\n';
    std::cout << "\nShare ownership:\n";
    std::shared_ptr<Trace> saved;
    {
        auto local = makeSharedTrace();
        saved = local;
        std::cout << "owners in block: " << saved.use_count() << '\n';
        reportShared(saved);
    }

    std::cout << "owners after block: " << saved.use_count() << '\n';
    saved.reset();
    std::cout << "after reset\n";

}
