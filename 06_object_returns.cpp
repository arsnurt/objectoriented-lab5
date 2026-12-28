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
// Intentionally incorrect: the returned address outlives the local object.
Base* func2() {
    Base local(42);
    return &local;
}

// Intentionally incorrect: the returned reference outlives the local object.
Base& func3() {
    Base local(42);
    return local;
}

Base func4() {
    Base* source = new Base(40);
    Base result = *source;
    delete source;
    return result;
}

Base* func5() {
    Base* localPointer = new Base(50);
    return localPointer;
}

Base& func6() {
    Base* localPointer = new Base(60);
    return *localPointer;
}

int main() {
    std::cout << "Before func1\n";
    Base result = func1();
    std::cout << "After func1: " << result.value << '\n';
    // Base* badPointer = func2();
    // Base& badReference = func3();
    std::cout << "\nBefore func4\n";
    Base valueResult = func4();
    std::cout << "After func4: " << valueResult.value << '\n';

    std::cout << "\nBefore func5\n";
    Base* pointerResult = func5();
    std::cout << "After func5: " << pointerResult->value << '\n';
    delete pointerResult;

    std::cout << "\nBefore func6\n";
    Base& referenceResult = func6();
    std::cout << "After func6: " << referenceResult.value << '\n';
    delete &referenceResult;
}
