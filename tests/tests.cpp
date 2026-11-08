#undef NDEBUG
#include <cassert>
#include "contiguous_struct.hpp"
#include "sharedstructs.hpp"

void testLazyContiguousStruct() {
    
}

void testContiguousStruct() {
    tchads::ContiguousTableStruct<tchads::CellItem<int>> cts(4, 5); // Initialise with counts
    assert(cts.rowCount() == 4);
    assert(cts.columnCount() == 5);
    assert(cts.itemCount() == cts.rowCount() * cts.columnCount());
    assert(cts.at(2, 1));
    assert(cts.at(6,9) == nullptr);
}

int main() {
    testContiguousStruct();
}