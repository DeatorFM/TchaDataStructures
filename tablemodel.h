#pragma once

#include <vector>
#include <cstdint>
#include "elements.h"

class WorkCell {
// This WorkCell filters saves changes to a Cell and applies them if accept() is called
private:
    uint64_t m_width;
    uint64_t m_cached_height;
    Cell& m_original_data;
    std::vector<Element> m_data;

public:
    WorkCell(Cell& cell);
    uint64_t height() const;
    uint64_t width() const;
    std::vector<Element>::const_iterator begin() const;
    std::vector<Element>::const_iterator end() const;
    Element* at(size_t irow);
    // void accept(size_t irow);
    // void decline(size_t irow);
    // void makeWorkElement(size_t icolumn);

};

class Cell {
private:
    uint64_t m_width;
    uint64_t m_cached_height;
    std::vector<Element> m_data;

public:
    Cell(uint64_t baseWidth);
    uint64_t height() const;
    uint64_t width() const;
    size_t capacity() const;
    size_t size() const;
    Element* at(size_t irow);

    template<typename T, typename... Args>
    void addElement(Args&&... args) {
        if (m_data.size() + 1 > m_data.capacity()) {
            m_data.reserve(m_data.capacity() + 20);
        }
        Element& var = m_data.emplace_back(std::in_place_type<T>, std::forward<Args>(args)...);
        BaseElement& element = std::get<T>(var);
        element.recalculateSize(m_width);
        m_cached_height += element.height();
    }
};


class Row {
private:
    std::vector<Cell> m_data;

public:
    Row(size_t columnCount);
    Row(Row& other);
    size_t capacity() const;
    size_t size() const;
    uint64_t height() const;
    void extendCapacity(size_t by);
    void appendColumns(size_t count);
    void erase(size_t column);
    Cell* at(size_t icolumn);

};

class TableModel {
private:
    size_t m_columns;
    std::vector<Row> m_data;

public:
    TableModel(size_t rowCount, size_t columnCount);
    void appendRows(size_t count);
    void appendColumns(size_t count);
    bool removeRow(size_t irow);
    bool removeColumn(size_t icolumn);
    size_t tableCapacity() const;
    size_t rowCount() const;
    size_t columnCount() const;
    Cell* at(size_t irow, size_t icolumn);
};