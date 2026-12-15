#include "testFile1.hpp"
#include <format>

void testFunc(const int& data) {

   logger().critical("Hello from testFunc. data's" + std::to_string(data) + "btw");
}