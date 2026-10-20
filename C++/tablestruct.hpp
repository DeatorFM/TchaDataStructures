#pragma once

#include <cstdint>
#include <concepts>

template<typename Cell> 
struct Row {
    size_t capacity;
    Cell* data;
};


// Encapsulates the core data structure with Args being the standard argument to emplace 
// Cell must be able to take "Header"

template<typename H> // Check if type 'Header' has two functions that return a new instance of 'Header'
concept Header = requires(H h) {
    { h.vertical() } -> std::same_as<H>;
    { h.horizontal() } -> std::same_as<H>;
};

template<typename C, typename H> // Check if type 'Cell' can be construicted of 'Header' reference
concept Cell = std::constructible_from<C, H&>;

template<typename C, typename H> // Check if both conditions are fulfilled to pass as template args for TableStruct
    requires Header<H> && Cell<C, H>
class TableStruct
{
private:
    size_t m_rowCount = 0;
    size_t m_columnCount = 0;
    size_t m_capacity = 0;
    Row<Cell>* m_data;
    Header* m_hheader;
    Header* m_vheader;

    void resize(size_t newSize);

public:
    TableStruct(size_t rowCount, size_t columnCount) 
        : m_rowCount(rowCount), m_columnCount(columnCount), m_capacity(rowCount + rowCount) {
        m_data = new Row<Cell>[m_capacity];
        m_hheader = new Header[columnCount + columnCount];
        m_vheader = new Header[m_capacity];
    }


    void appendRows(size_t count);
    void appendColumns(size_t count);
    bool removeRow(size_t irow);
    bool removeColumn(size_t icolumn);
    size_t tableCapacity() const;
    size_t rowCount() const;
    size_t columnCount() const;
    C* TableModel::at(size_t irow, size_t icolumn) {
        if (irow < m_data.size()) {
            Row& row = m_data.at(irow);
            return row.at(icolumn);
        }
        return nullptr;
}
};
