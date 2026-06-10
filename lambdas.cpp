#include <iostream>


int main()
{
    // Basic lambda functions with parameters
    auto add = [](int a, int b) {
        return a + b;
    };
    
    std::cout << add(10, 20) << std::endl;
    
    // Lambda without parameters
    auto helloWorld = []() {
        std::cout << "Hello World" << std::endl;
    };
    
    helloWorld();
    
    // Generic Lambda
    auto genericLambda = [](auto a, auto b) {
        return a + b;
    };
    
    std::cout << genericLambda(1.2, 3.5) << std::endl;
    std::cout << genericLambda(1, 3) << std::endl;
    std::cout << genericLambda(std::string("Hello"), std::string("World")) << std::endl;
    
    //lambda with captures by value and reference
    int a = 10;
    int b = 20;
    auto captures = [a, &b] () {
        // a = 500; This is read only, will give error if it is uncommented
        b = 500; // The value of b will be changed
        std::cout << "Inside function: a = " << a << ", b = " << b << std::endl;
    };
    captures();
    std::cout << "Outside function: a = " << a << ", b = " << b << std::endl;
    
    
    // capture everything by value
    auto capturesAllByValue = [=] {
        std::cout << a << " " << b << std::endl;
        //~ a = b; //will throw error 
    };
    capturesAllByValue();
    
    
    // capture everything by references
    auto captureAllByReference = [&] {
      a = b;  
    };
    captureAllByReference();
    std::cout << a << " " << b << std::endl;
    
    
    // capture everything by value except b (b is captured by reference)
    int c = -111;
    auto captureByValueExcept = [=,&b]() {
        //~ a = 1; // will thrown an error
        b = 1;
        //~ c = 1; // will thrown an error
    };
    captureByValueExcept();
    std::cout << "[captureByValueExcept] a: " << a << ", b: " << b << ", c: " << c << std::endl;
    
    // capture everything by reference except b (b is captured by value)
    auto captureByReferenceExcept = [&, b] () { 
        a = 1;
        //~ b = 1; // will throw an error
        c = 1;
    };
    captureByReferenceExcept();
    std::cout << "[captureByReferenceExcept] a: " << a << ", b: " << b << ", c: " << c << std::endl;
    
    // Mutable lambda
    int x = 10;
    auto mutableLambda = [x]() mutable{ // without mutable x++ will throw error
        x++;
        std::cout << x << std::endl;
    };
    mutableLambda();
    std::cout << x << std::endl;
    
    
    
    return 0;
}
