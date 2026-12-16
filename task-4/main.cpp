#include <iostream>
#include "CSVParser.h"

int main() {
    std::tuple<int, double, std::string> myTuple(42, 3.14, "Hello");
    std::cout << myTuple << std::endl;
    return 0;
}