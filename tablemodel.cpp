#include <algorithm>
#include "tablemodel.h"


WorkCell::WorkCell(const Cell& cell) 
    : m_width(cell.width()), m_cached_height(cell.height()), m_original_data(cell) {
        m_data = std::vector<Element*>;
        m_data.reserve(m_original_data.capacity())
    }

Cell::Cell(uint64_t baseWidth) : m_width(baseWidth), m_cached_height(30) {
    m_data = std::vector<Element>();
    m_data.reserve(20);
}

uint64_t Cell::height() const {
    return m_cached_height;
}

std::vector<Element>::const_iterator Cell::begin() const {
    return m_data.begin();
}

std::vector<Element>::const_iterator Cell::end() const {
    return m_data.end();
}

Row::Row(size_t columnCount) {
    m_data = std::vector<Cell>();
    m_data.reserve(columnCount + 25);
    for (size_t i = 0; i < columnCount; ++i) {
        m_data.emplace_back();
    }
}  

size_t Row::capacity() const {
    return m_data.capacity();
}

size_t Row::size() const {
    return m_data.size();
}

uint64_t Row::height() const {
    if (size() > 0) {
        auto cell = std::max_element(m_data.begin(), m_data.end(), [&](const Cell& a, const Cell& b){return a.height() < b.height();});
        return cell->height();
    }
}

void Row::extendCapacity(size_t by) {
    m_data.reserve(m_data.capacity() + by);
}

void Row::appendColumns(size_t count) {
    for (size_t i = 0; i < count; ++i) {
        m_data.emplace_back();
    }
}

void Row::erase(size_t icolumn) {
    m_data.erase(m_data.begin() + icolumn);
}

Cell* Row::at(size_t icolumn) {
    if (icolumn < m_data.size()) {
        return &(m_data.data()[icolumn]);
    }
    return nullptr;
}


TableModel::TableModel(size_t rowCount, size_t columnCount) : m_columns(columnCount) {
    m_data = std::vector<Row>();
    m_data.reserve(rowCount + 50);
    appendRows(rowCount);
}

void TableModel::appendRows(size_t count) {
    if (m_data.size() + count < m_data.capacity()) {
        for (size_t i = 0; i < count; ++i) {
            m_data.emplace_back(m_columns);
        }       
    } else {
        m_data.reserve(m_data.capacity() + count + 50);
        appendRows(count);
    }
}

void TableModel::appendColumns(size_t count) {
    for (Row& row : m_data) {
        if (row.size() + count < row.capacity()) {
            row.appendColumns(count);
        } else {
            row.extendCapacity(count + 25);
            row.appendColumns(count);
        }
        ++m_columns;
    }
}

bool TableModel::removeRow(size_t irow) {
    if (irow < m_data.size()) {
        m_data.erase(m_data.begin() + irow);
        // m_data.shrink_to_fit();
        return true;
    }
    return false;
}

bool TableModel::removeColumn(size_t icolumn) {
    if (icolumn < m_columns) {
        for (Row& row : m_data) {
            row.erase(icolumn);
        }
        --m_columns;
        return true;
    }
    return false;
}

size_t TableModel::rowCapacity() const {
    if (m_data.size() > 0) {
        const std::vector<Row>::const_iterator max_row = std::max_element(m_data.begin(), m_data.end(), [&](const Row& a, const Row& b){return a.capacity() < b.capacity();});
        return max_row->capacity();
    }
    return 0;
}

size_t TableModel::tableCapacity() const {
    return m_data.capacity();    
}

size_t TableModel::rowCount() const {
    return m_data.size();
}

size_t TableModel::columnCount() const {
    return m_columns;
}

Cell* TableModel::at(size_t irow, size_t icolumn) {
    if (irow < m_data.size()) {
        Row& row = m_data.at(irow);
        return row.at(icolumn);
    }
    return nullptr;
}

