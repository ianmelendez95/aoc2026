#include <iostream>
#include <Day1.hpp>

int main() {
    std::cout << "Hello World" << std::endl;

    const auto res = mathfunctions::sqrt(25);
    std::cout << "Sqrt of 25 is: " << res << std::endl;
}
