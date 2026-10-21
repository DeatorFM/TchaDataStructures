#pragma once

#include <cstdint>
#include <concepts>
#include <vector>




// Encapsulates the core data structure with Args being the standard argument to emplace 
// Cell must be able to take "Header"

template<typename H> // Check if type 'Header' has two functions that return a new instance of 'Header'
concept Header = requires(H h) {
    { h.vertical() } -> std::same_as<H>;
    { h.horizontal() } -> std::same_as<H>;
    { h.size() } -> uint32_t;
};

template<typename C, typename H> // Check if type 'Cell' can be construicted of 'Header' reference
concept Cell = std::constructible_from<C, H&>;

template<typename C, typename H> // Check if both conditions are fulfilled to pass as template args for Row
    requires Header<H> && Cell<C, H>
class Row {
private:
    H m_headerItem;
    size_t m_capacity;
    C* m_data;

    void resize(size_t newSize) {
        if (newSize != m_capacity) {
            /* ... */
        }
    }

public:
    Row(H header, size_t capacity) : m_headerItem(header), m_capacity(capacity) {
        m_data = new C[capacity];
    }

    void emplace(size_t icolumn, H& headerItem) {
        data[icolumn] = C(headerItem);
    }

    void remove(size_t icolumn) {
        m_data[icolumn] = NULL;
    }

    C* operator[](size_t icolumn) {
        return m_data + icolumn;
    }
};

template<typename C, typename H> // Check if both conditions are fulfilled to pass as template args for TableStruct
    requires Header<H> && Cell<C, H>
class TableStruct // 40b
{
private:
    size_t m_columnCount = 0; // 8b
    Header* m_hheader; // 8b
    std::vector<Row<C,H>> m_data;  // 24b  

    void resizeColumns(size_t newSize); // Resize to smaller or larger capacity and move all data
    void dropna(size_t atRow); // Shift column data to close empty gaps

public:
    TableStruct(size_t rowCount, size_t columnCount) 
        : m_columnCount(columnCount) {
        m_data = new std::vector<Row<C, H>>(rowCount * 2);
        m_hheader = new Header[columnCount + columnCount];

        for (size_t i = 0; i < columnCount; ++i) {
            m_hheader[i] = H.vertical();
        }
    }

    void appendRows(size_t count) {
        if (m_rowCount + count < m_capacity) {
            for (size_t i = m_rowCount; i < m_rowCount + count; ++i) 
                C* cells = new C[columnCount * 2];
                for (size_t icolumn = 0; icolumn < columnCount; ++i) {
                    cells[icolumn] = C(m_hheader[icolumn]);
                }
                m_data[i] = Row(columnCount * 2, cells);
                m_vheader[i] = H.vertical();
            m_rowCount += count
        } else {
            resize(m_capacity + count * 2);
            appendRows(count);
    };

    void appendColumns(size_t count) {
        for (size_t i = m_columnCount; i < columnCount + count; ++i) {
            Row* row = &m_data[i];
        } 
    }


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
