#define NDBUG

#include <cassert>
#include <print>

#include "contiguous_struct.hpp"

void testContiguousStruct() {
    tchads::ContiguousTableStruct<int> test_struct(4, 5); // Initialise with counts
    assert(test_struct.rowCount() == 4);
    assert(test_struct.columnCount() == 5);
    assert(test_struct.itemCount() == test_struct.rowCount() * test_struct.columnCount());
    assert(test_struct.at(2, 1));
    assert(test_struct.at(6,9) == nullptr);
}

void testTreeStruct() {

}

int main() {
    testContiguousStruct();
    testTreeStruct();
    std::print("All tests successful!!");
}