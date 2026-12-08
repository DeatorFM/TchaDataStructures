#undef NDEBUG

#include <print>
#include <string>

#include "contiguous_struct.hpp"
#include "tree_struct.hpp"

// #define ASSERT_LOG(cond, success_msg, fail_msg) \
//     assert(cond && "[FAILED] " fail_msg); \
//     std::println("[SUCCESS] {}", success_msg);

template<typename T>
void assert_log(T actual, T expected, std::string name) {
    if (actual == expected)
        std::println("[SUCCESS] Checked {} - Expected: {} <> Actual: {}", name, expected, actual);
    else {
        std::println("[FAILED] Checked {} - Expected: {} <> Actual: {}", name, expected, actual);
        std::fflush(stdout);
        std::abort();
    }
}

void testCTSSetAndAt() {
    tchads::ContiguousTableStruct<int> t(3, 4);
    int value = 42; // lvalue: set(CellItem) and set(CellItem&&) are ambiguous for rvalues
    assert_log<bool>(t.set(value, 1, 2), true, "set(42) at (1, 2) succeeds");
    assert_log<int>(*t.at(1, 2), 42, "at(1, 2) returns stored value");
    assert_log<bool>(t.set(value, 3, 0), false, "set at row == rowCount fails");
    assert_log<bool>(t.set(value, 0, 4), false, "set at column == columnCount fails");
    assert_log<bool>(t.at(3, 0) == nullptr, true, "at(3, 0) is nullptr");
    assert_log<bool>(t.at(0, 4) == nullptr, true, "at(0, 4) is nullptr");
}

void testCTSAppendRows() {
    tchads::ContiguousTableStruct<int> t(2, 3);
    int value = 7;
    t.set(value, 1, 2);
    t.appendRows(2);
    assert_log<size_t>(t.rowCount(), 4, "Row count after appendRows(2)");
    assert_log<size_t>(t.columnCount(), 3, "Column count unchanged after appendRows");
    assert_log<size_t>(t.itemCount(), 12, "Item count after appendRows(2)");
    assert_log<int>(*t.at(1, 2), 7, "Existing value preserved after appendRows");
    assert_log<bool>(t.at(3, 2) != nullptr, true, "New row (3, 2) is valid");
}

void testCTSAppendColumns() {
    tchads::ContiguousTableStruct<int> t(2, 2);
    int a = 1, b = 2, c = 3, d = 4;
    t.set(a, 0, 0); t.set(b, 0, 1);
    t.set(c, 1, 0); t.set(d, 1, 1);
    t.appendColumns(2);
    assert_log<size_t>(t.rowCount(), 2, "Row count unchanged after appendColumns");
    assert_log<size_t>(t.columnCount(), 4, "Column count after appendColumns(2)");
    assert_log<size_t>(t.itemCount(), 8, "Item count after appendColumns(2)");
    assert_log<int>(*t.at(0, 1), 2, "Value (0, 1) preserved after appendColumns");
    assert_log<int>(*t.at(1, 0), 3, "Value (1, 0) preserved after appendColumns");
    assert_log<int>(*t.at(1, 1), 4, "Value (1, 1) preserved after appendColumns");
    assert_log<bool>(t.at(1, 3) != nullptr, true, "New column (1, 3) is valid");
}

void testCTSRemoveColumn() {
    tchads::ContiguousTableStruct<int> t(2, 3);
    int v[2][3] = {{1, 2, 3}, {4, 5, 6}};
    for (int r = 0; r < 2; ++r)
        for (int c = 0; c < 3; ++c)
            t.set(v[r][c], r, c);

    assert_log<bool>(t.removeColumn(1), true, "removeColumn(1) succeeds");
    assert_log<size_t>(t.columnCount(), 2, "Column count after removeColumn");
    assert_log<size_t>(t.itemCount(), 4, "Item count after removeColumn");
    assert_log<int>(*t.at(0, 1), 3, "Value (0, 1) shifted after removeColumn");
    assert_log<int>(*t.at(1, 0), 4, "Value (1, 0) unchanged after removeColumn");
    assert_log<int>(*t.at(1, 1), 6, "Value (1, 1) shifted after removeColumn");
    assert_log<bool>(t.removeColumn(2), false, "removeColumn out of range fails");
}

void testCTSRemoveRow() {
    tchads::ContiguousTableStruct<int> t(3, 2);
    int v[3][2] = {{1, 2}, {3, 4}, {5, 6}};
    for (int r = 0; r < 3; ++r)
        for (int c = 0; c < 2; ++c)
            t.set(v[r][c], r, c);

    assert_log<bool>(t.removeRow(1), true, "removeRow(1) succeeds");
    assert_log<size_t>(t.rowCount(), 2, "Row count after removeRow");
    assert_log<size_t>(t.itemCount(), 4, "Item count after removeRow");
    assert_log<int>(*t.at(1, 0), 5, "Value (1, 0) shifted after removeRow");
    assert_log<int>(*t.at(1, 1), 6, "Value (1, 1) shifted after removeRow");
    assert_log<bool>(t.removeRow(2), false, "removeRow out of range fails");
}

void testLazyContiguousStruct() {
    tchads::LazyContiguousStruct<int> t(5, 5);
    assert_log<size_t>(t.rowCount(), 5, "Lazy row count");
    assert_log<size_t>(t.columnCount(), 5, "Lazy column count");
    assert_log<size_t>(t.itemCount(), 0, "Lazy item count is 0 before any set");
    assert_log<bool>(t.at(5, 0) == nullptr, true, "Lazy at(5, 0) is nullptr");

    int value = 9;
    assert_log<bool>(t.set(value, 2, 3), true, "Lazy set at (2, 3) succeeds");
    assert_log<int>(*t.at(2, 3), 9, "Lazy at(2, 3) returns stored value");
    assert_log<bool>(t.itemCount() < 25, true, "Lazy storage is not fully realized");
    assert_log<bool>(t.set(value, 5, 5), false, "Lazy set out of range fails");

    t.appendRows(2);
    t.appendColumns(1);
    assert_log<size_t>(t.rowCount(), 7, "Lazy row count after appendRows(2)");
    assert_log<size_t>(t.columnCount(), 6, "Lazy column count after appendColumns(1)");
    assert_log<int>(*t.at(2, 3), 9, "Lazy value preserved after append");
}

void testContiguousStruct() {
    tchads::ContiguousTableStruct<int> test_struct(4, 5); // Initialise with counts
    assert_log<size_t>(test_struct.rowCount(), 4, "Row count");
    assert_log<size_t>(test_struct.columnCount(), 5, "Column Count");
    assert_log<size_t>(test_struct.itemCount(), test_struct.rowCount() * test_struct.columnCount(), "Item count = row count x column count");
    assert_log<bool>(test_struct.at(2, 1) != nullptr, true, "Index (2, 1) is valid");
    assert_log<bool>(test_struct.at(6, 9) == nullptr, true, "Index (6, 9) is nullptr.");
}

void testTTSConstruction() {
    tchads::TreeTableStruct<int> t(4, 5);
    assert_log<size_t>(t.rowCount(), 4, "TTS row count");
    assert_log<size_t>(t.columnCount(), 5, "TTS column count");
    assert_log<bool>(t.at(3, 4) != nullptr, true, "TTS at(3, 4) is valid");
    assert_log<bool>(t.at(4, 0) == nullptr, true, "TTS at(4, 0) is nullptr");
    assert_log<bool>(t.at(0, 5) == nullptr, true, "TTS at(0, 5) is nullptr");
}

void testTTSSetAndAt() {
    tchads::TreeTableStruct<int> t(3, 4);
    int value = 42;
    assert_log<bool>(t.set(value, 1, 2), true, "TTS set(42) at (1, 2) succeeds");
    assert_log<int>(*t.at(1, 2), 42, "TTS at(1, 2) returns stored value");
    assert_log<bool>(t.set(value, 3, 0), false, "TTS set at row == rowCount fails");
    assert_log<bool>(t.set(value, 0, 4), false, "TTS set at column == columnCount fails");
}

void testTTSAppend() {
    tchads::TreeTableStruct<int> t(2, 2);
    int value = 7;
    t.set(value, 1, 1);

    t.appendRows(2);
    assert_log<size_t>(t.rowCount(), 4, "TTS row count after appendRows(2)");
    assert_log<size_t>(t.columnCount(), 2, "TTS column count unchanged after appendRows");
    assert_log<int>(*t.at(1, 1), 7, "TTS value preserved after appendRows");

    t.appendColumns(3);
    assert_log<size_t>(t.columnCount(), 5, "TTS column count after appendColumns(3)");
    assert_log<size_t>(t.rowCount(), 4, "TTS row count unchanged after appendColumns");
    assert_log<int>(*t.at(1, 1), 7, "TTS value preserved after appendColumns");
    assert_log<bool>(t.at(3, 4) != nullptr, true, "TTS new cell (3, 4) is valid"); // THIS FAILS NEEDS TO BE FIXED !!
}

void testTTSRemoveColumn() {
    tchads::TreeTableStruct<int> t(2, 3);
    int v[2][3] = {{1, 2, 3}, {4, 5, 6}};
    for (int r = 0; r < 2; ++r)
        for (int c = 0; c < 3; ++c)
            t.set(v[r][c], r, c);

    assert_log<bool>(t.removeColumn(1), true, "TTS removeColumn(1) succeeds");
    assert_log<size_t>(t.columnCount(), 2, "TTS column count after removeColumn");
    assert_log<int>(*t.at(0, 1), 3, "TTS value (0, 1) shifted after removeColumn");
    assert_log<int>(*t.at(1, 0), 4, "TTS value (1, 0) unchanged after removeColumn");
    assert_log<bool>(t.removeColumn(2), false, "TTS removeColumn out of range fails");
}

void testTTSRemoveRow() {
    tchads::TreeTableStruct<int> t(3, 2);
    int v[3][2] = {{1, 2}, {3, 4}, {5, 6}};
    for (int r = 0; r < 3; ++r)
        for (int c = 0; c < 2; ++c)
            t.set(v[r][c], r, c);

    assert_log<bool>(t.removeRow(1), true, "TTS removeRow(1) succeeds");
    assert_log<size_t>(t.rowCount(), 2, "TTS row count after removeRow");
    assert_log<int>(*t.at(1, 0), 5, "TTS value (1, 0) shifted after removeRow");
    assert_log<int>(*t.at(1, 1), 6, "TTS value (1, 1) shifted after removeRow");
    assert_log<bool>(t.removeRow(2), false, "TTS removeRow out of range fails");
}

void testLazyTreeStruct() {
    tchads::LazyTreeTableStruct<int> t(5, 5);
    assert_log<size_t>(t.rowCount(), 5, "LazyTTS row count");
    assert_log<size_t>(t.columnCount(), 5, "LazyTTS column count");
    assert_log<bool>(t.at(5, 0) == nullptr, true, "LazyTTS at(5, 0) is nullptr");
    assert_log<int>(*t.at(4, 4), 0, "LazyTTS unrealized cell reads as default value");

    int value = 9;
    assert_log<bool>(t.set(value, 2, 3), true, "LazyTTS set at (2, 3) succeeds");
    assert_log<int>(*t.at(2, 3), 9, "LazyTTS at(2, 3) returns stored value");
    assert_log<bool>(t.set(value, 5, 5), false, "LazyTTS set out of range fails");

    t.appendRows(2);
    t.appendColumns(1);
    assert_log<size_t>(t.rowCount(), 7, "LazyTTS row count after appendRows(2)");
    assert_log<size_t>(t.columnCount(), 6, "LazyTTS column count after appendColumns(1)");
    assert_log<int>(*t.at(2, 3), 9, "LazyTTS value preserved after append");

    assert_log<bool>(t.removeRow(6), true, "LazyTTS removeRow(6) succeeds");
    assert_log<size_t>(t.rowCount(), 6, "LazyTTS row count after removeRow");
    assert_log<bool>(t.removeColumn(5), true, "LazyTTS removeColumn(5) succeeds");
    assert_log<size_t>(t.columnCount(), 5, "LazyTTS column count after removeColumn");
    assert_log<bool>(t.removeRow(6), false, "LazyTTS removeRow out of range fails");
}


int main() {
    testContiguousStruct();
    testCTSAppendColumns();
    testCTSAppendRows();
    testCTSRemoveColumn();
    testCTSRemoveRow();
    testCTSSetAndAt();
    
    testTTSConstruction();
    testTTSSetAndAt();
    testTTSAppend();
    testTTSRemoveColumn();
    testTTSRemoveRow();
    testLazyTreeStruct();
    std::print("All tests successful!!");
}