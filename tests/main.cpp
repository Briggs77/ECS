#include <iostream>
#include "test.h"
#include "Test1.hpp"
#include "Test2.hpp"
#include "Test3.hpp"
#include "Test4.hpp"
#include "Test5.hpp"

void runTests() {
    std::cout << "[Test] Running tests...\n";
    test1();
    test2();   
    test3();
    test4();
    test5();
}

int main() {
    std::cout << "Starting Test Executable...\n";
    runTests();
    return 0;
}
