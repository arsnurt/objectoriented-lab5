#include <iostream>

struct Base {
    int value;

    explicit Base(int initialValue) : value(initialValue) {
        std::cout << "Base(" << value << ")\n";
    }

    Base(const Base& other) : value(other.value) {
        std::cout << "Base copy(" << value << ")\n";
    }

    ~Base() {
        std::cout << "~Base(" << value << ")\n";
    }
};

Base func1() {
    Base local(42);
    std::cout << "func1: returning local\n";
    return local;
}

int main() {
    std::cout << "Before func1\n";
    Base result = func1();
    std::cout << "After func1: " << result.value << '\n';
}
