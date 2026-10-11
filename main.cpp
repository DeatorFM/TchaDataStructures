#include <print>
#include "tablemodel.h"

int main() {
    TableModel model = {10, 5};
    std::println("Rows: {}, Columns: {}, Table Capacity: {}, Row Capacity: {}", model.rowCount(), model.columnCount(), model.tableCapacity(), model.rowCapacity());
    model.appendRows(70);
    std::println("Rows: {}, Columns: {}, Table Capacity: {}, Row Capacity: {}", model.rowCount(), model.columnCount(), model.tableCapacity(), model.rowCapacity()); 
    auto cell = model.at(25, 2);
    if (cell != nullptr) {
        std::println("Index inside range");
    }

    auto cell2 = model.at(500, 500);
    if (cell2 == nullptr) {
        std::println("Indexes out of range");
    }
    
    model.removeRow(50);
    std::println("New row count: {}", model.rowCount());
}