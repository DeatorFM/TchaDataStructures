#pragma once

#include <vector>
#include "shared_structs.hpp"

namespace tchads {

template<typename CellItem>
struct ColumnVector {
    std::vector<CellItem> data;

#ifdef HORIZONTAL_HEADER
    tchads::HorizontalHeader headerItem{};
#endif

    ColumnVector() {
        data = std::vector<CellItem>();
    }

    
    ColumnVector(size_t rowCount) {
        data = std::vector<CellItem>(rowCount * 2);
        data.resize(rowCount);
    }

    ColumnVector(ColumnVector<CellItem>&& other) noexcept {
        data = std::move(other.data);
#ifdef HORIZONTAL_HEADER
        headerItem = std::move(other.headerItem);
#endif
    }

    ColumnVector& operator=(const ColumnVector& other) {
        if (this != &other) {
            data = other.data;
#ifdef HORIZONTAL_HEADER
            headerItem = other.headerItem;
#endif
        }
        return *this;
    }

    ColumnVector& operator=(ColumnVector&& other) {
        if (this != &other) {
            data = std::move(other.data);
#ifdef HORIZONTAL_HEADER
            headerItem = std::move(other.headerItem);
#endif
        }
        return *this;
    }

    size_t size() const noexcept {
        return data.size();
    }

};

template<typename CellItem>
class TreeTableStruct {
protected:
    std::vector<ColumnVector<CellItem>> m_columnData;

#ifdef VERTICAL_HEADER
    std::vector<tchads::VerticalHeader> m_vheaderData;
#endif

public:
    TreeTableStruct() {
        m_columnData = std::vector<ColumnVector<CellItem>>(2 * 2);
        appendColumns(2);
        appendRows(2);

    }

    TreeTableStruct(size_t rowCount, size_t columnCount) {
        m_columnData = std::vector<ColumnVector<CellItem>>(columnCount);
        m_columnData.reserve(columnCount * 2);
        appendRows(rowCount);

    }

    size_t columnCount() const {
        return m_columnData.size();
    }

    size_t rowCount() const {
        if (columnCount() > 0) {
            const ColumnVector<CellItem>& column =  m_columnData.at(0);
            return column.size();

        }
        return 0;
    }

    void appendColumns(size_t count) {
        if (m_columnData.size() + count > m_columnData.capacity())
            m_columnData.reserve(m_columnData.capacity() + count * 2);

        for (int i = 0; i < count; ++i) {
            m_columnData.emplace_back(rowCount());
        }
    }

    void appendRows(size_t count) {
        for (ColumnVector<CellItem>& column : m_columnData) {
            if (column.size() + count > column.data.capacity())
                column.data.reserve(column.data.capacity() + count * 2);
            column.data.resize(column.size() + count);

#ifdef VERTICAL_HEADER
        if (m_vheaderData.size() + count > m_vheaderData.capacity())
            m_vheaderData.reserve(m_vheaderData.capacity() + count * 2);    
        m_vheaderData.resize(m_vheaderData.size() + count);
#endif
        }
    }

    bool removeColumn(int icolumn) {
        if (icolumn < columnCount()) {
            m_columnData.erase(m_columnData.begin() + icolumn);
            return true;
        }
        return false;
    }

    bool removeRow(int irow) {
        if (irow < rowCount()) {
            for (ColumnVector<CellItem>& column : m_columnData) {
                column.data.erase(column.data.begin() + irow);
            }
            return true;
        }
        return false;
    }

    const CellItem* at(int irow, int icolumn) const {
        if (irow < rowCount() && icolumn < columnCount()) {
            const ColumnVector<CellItem>& column = m_columnData.at(icolumn);
            return &column.data.at(irow);
        }
        return nullptr;
    }

    bool set(CellItem item, int irow, int icolumn) {
        if (irow < rowCount() && icolumn < columnCount()) {
            ColumnVector<CellItem>& column = m_columnData.at(icolumn);
            column.data[irow] = std::move(item);
            return true;
        }
        return false;
    }

    bool set(CellItem* item, int irow, int icolumn) {
        if (irow < rowCount() && icolumn < columnCount()) {
            ColumnVector<CellItem>& column = m_columnData.at(icolumn);
            column.data[irow] = std::move(item);
            return true;
        }
        return false;
    }

    bool set(CellItem&& item, int irow, int icolumn) {
        if (irow < rowCount() && icolumn < columnCount()) {
            ColumnVector<CellItem>& column = m_columnData.at(icolumn);
            column.data[irow] = std::move(item);
            return true;
        }
        return false;
    }

#ifdef HORIZONTAL_HEADER
    const tchads::HorizontalHeader* hheaderAt(int icolumn) const {
        if (icolumn < columnCount()) {
            ColumnVector<CellItem>& column = m_columnData.at(icolumn);
            return &column.hheaderItem;
        }
        return nullptr;
    }

    bool setHHeader(HorizontalHeader item, int icolumn) {
        if (icolumn < columnCount()) {
            ColumnVector& column = m_columnData.at(icolumn);
            column.headerItem = std::move(item);
            return true;
        }
        return false;
    }

    bool setHHeader(HorizontalHeader* item, int icolumn) {
        if (icolumn < columnCount()) {
            ColumnVector<CellItem>& column = m_columnData.at(icolumn);
            column.headerItem = std::move(item);
            return true;
        }
        return false;
    }

    bool setHHeader(HorizontalHeader&& item, int icolumn) {
        if (icolumn < columnCount()) {
            ColumnVector<CellItem>& column = m_columnData.at(icolumn);
            column.headerItem = std::move(item);
            return true;
        }
        return false;
    }
#endif

#ifdef VERTICAL_HEADER
    const tchads::VerticalHeader* vheaderAt(int irow) const {
        if (irow < rowCount()) 
            return &m_vheaderData.at(irow);
        return nullptr;
    }

    bool setVHeader(VerticalHeader item, int irow) {
        if (irow < rowCount()) {
            m_vheaderData[irow] = std::move(item);
            return true;
        }
        return false;

    }

    bool setVHeader(VerticalHeader* item, int irow) {
        if (irow < rowCount()) {
            m_vheaderData[irow] = std::move(item);
            return true;
        }
        return false;
    }

    bool setVHeader(VerticalHeader&& item, int irow) {
        if (irow < rowCount()) {
            m_vheaderData[irow] = std::move(item);
            return true;
        }
        return false;
    }

#endif

};

template<typename CellItem>
class LazyTreeTableStruct : public TreeTableStruct<CellItem> {
    using TTS = TreeTableStruct<CellItem>;
    using TTS::m_columnData;


    #ifdef VERTICAL_HEADER
        using TTS::m_vheaderData;
    #endif

private:
    size_t m_logicalRowCount;
    size_t m_logicalColumnCount;

    size_t realizedRowCount() {
        if (realizedColumnCount() > 0) {
            ColumnVector<CellItem>& column = m_columnData.at(0);
            return column.size();
        }
        return 0;
    }

    size_t realizedColumnCount() {
        return m_columnData.size();
    }

#ifdef HORIZONTAL_HEADER
    size_t realizedHHeaderCount() {
        return realizedColumnCount();
    }
#endif

#ifdef VERTICAL_HEADER
    size_t realizedVHeaderCount() {
        return m_vheaderData.size();
    }
#endif

    void fillCells(int toRow, int toColumn) {
        if (toRow < m_logicalRowCount && toColumn < m_logicalColumnCount) {
            if (m_columnData.capacity() < toColumn + 1)
                m_columnData.reserve(m_columnData.capacity() + (toColumn + 1) * 2);
            
                while (realizedColumnCount() < toColumn + 1) {
                    m_columnData.emplace_back(realizedRowCount());
                }

            for (ColumnVector<CellItem>& column : m_columnData) {
                if (column.data.capacity() < toRow + 1)
                    column.data.reserve(column.data.capacity() + (toRow + 1) * 2);
                column.data.resize(toRow + 1);
            }
        }
    }

public:
    LazyTreeTableStruct() : m_logicalRowCount(2), m_logicalColumnCount(2) {
        m_columnData = std::vector<ColumnVector<CellItem>>();

#ifdef VERTICAL_HEADER
        m_vheaderData = std::vector<tchads::VerticalHeader>();
#endif
    }

    LazyTreeTableStruct(size_t rowCount = 2, size_t columnCount = 2) 
        : m_logicalRowCount(rowCount), m_logicalColumnCount(columnCount) {
        m_columnData = std::vector<ColumnVector<CellItem>>();

#ifdef VERTICAL_HEADER
        m_vheaderData = std::vector<tchads::VerticalHeader>();
#endif
    }

    size_t rowCount() {
        return m_logicalRowCount;
    }

    size_t columnCount() {
        return m_logicalColumnCount;
    }

    void appendRows(size_t count) {
        m_logicalRowCount += count;
    }

    void appendColumns(size_t count) {
        m_logicalColumnCount += count;
    }

    bool removeRow(int irow) {
        if (realizedRowCount() - 1 > irow) {
            if (TTS::removeRow(irow))
                --m_logicalRowCount;
            return true;
        }
        if (irow < m_logicalRowCount) {
            --m_logicalRowCount;
            return true;
        }
        return false;
    }

    bool removeColumn(int icolumn) {
        if (realizedColumnCount() > icolumn) {
            if (TTS::removeColumn(icolumn))
                --m_logicalColumnCount;
            return true;
        }
        if (icolumn < m_logicalColumnCount) {
            --m_logicalColumnCount;
            return true;
        }
        return false;
    }

    const CellItem* at(int irow, int icolumn) {
        if (irow < m_logicalRowCount && icolumn < m_logicalColumnCount) {
            if (irow < realizedRowCount() && icolumn < realizedColumnCount()) {
                ColumnVector<CellItem>& column = m_columnData.at(icolumn);
                return &column.data.at(irow);
            }
            CellItem* cell = new CellItem();
            return cell;
        }
        return nullptr;
    }

    bool set(CellItem item, int irow, int icolumn) {
        if (irow < m_logicalRowCount && icolumn < m_logicalColumnCount) {
            if (irow + 1 > realizedRowCount() || icolumn + 1 > realizedColumnCount())
                fillCells(irow, icolumn);
            ColumnVector<CellItem>& column = m_columnData.at(icolumn);
            column.data[irow] = std::move(item);
            return true;
        }
        return false;
    }

    bool set(CellItem* item, int irow, int icolumn) {
        if (irow < m_logicalRowCount && icolumn < m_logicalColumnCount) {
            if (irow + 1 > realizedRowCount() || icolumn + 1 > realizedColumnCount()) 
                fillCells(irow, icolumn);
            ColumnVector<CellItem>& column = m_columnData.at(icolumn);
            column.data[irow] = std::move(item);
            return true;
        }
        return false;
    }

    bool set(CellItem&& item, int irow, int icolumn) {
        if (irow < m_logicalRowCount && icolumn < m_logicalColumnCount) {
            if (irow + 1 > realizedRowCount() || icolumn + 1 > realizedColumnCount()) 
                fillCells(irow, icolumn);
            ColumnVector<CellItem>& column = m_columnData.at(icolumn);
            column.data[irow] = std::move(item);
            return true;
        }
        return false;
    }

#ifdef HORIZONTAL_HEADER
    const HorizontalHeader* hheaderAt(int icolumn) {
        if (icolumn < columnCount()) {
            if (icolumn < realizedColumnCount()) {
                HorizontalHeader* header = new HorizontalHeader();
                return header;
            }
            ColumnVector<CellItem>& column = m_columnData.at(icolumn);
            return &column.headerItem;
        }
        return nullptr;

    }

    bool setHHeader(HorizontalHeader item, int icolumn) {
        if (icolumn < m_logicalColumnCount) {
            if (icolumn < realizedColumnCount())
                fillCells(rowCount() - 1, icolumn);
            ColumnVector<CellItem>& column = m_columnData.at(icolumn);
            column.headerItem = std::move(item);
            return true;
        }
        return false;
    }

    bool setHHeader(HorizontalHeader* item, int icolumn) {
        if (icolumn < m_logicalColumnCount) {
            if (icolumn < realizedColumnCount())
                fillCells(rowCount() - 1, icolumn);
            ColumnVector<CellItem>& column = m_columnData.at(icolumn);
            column.headerItem = std::move(item);
            return true;
        }
        return false;
    }

    bool setHHeader(HorizontalHeader&& item, int icolumn) {
        if (icolumn < m_logicalColumnCount) {
            if (icolumn < realizedColumnCount())
                fillCells(rowCount() - 1, icolumn);
            ColumnVector<CellItem>& column = m_columnData.at(icolumn);
            column.headerItem = std::move(item);
            return true;
        }
        return false;
    }

#endif

#ifdef VERTICAL_HEADER
    const VerticalHeader* vheaderAt(int irow) {
        if (irow < m_logicalRowCount) {
            if (irow < realizedRowCount() - 1) {
                VerticalHeader* header = new VerticalHeader();
                return header;
            }
            VerticalHeader& header = m_vheaderData.at(irow);
            return &header;
        }
        return nullptr;

    }

    bool setVHeader(VerticalHeader item, int irow) {
        if (irow < m_logicalRowCount) {
            if (irow < realizedRowCount() - 1) {
                m_vheaderData.reserve((irow + 1) * 2);
                m_vheaderData.resize(irow + 1);
            }
            m_vheaderData[irow] = std::move(item);
            return true;
        }
        return false;
    }

    bool setVHeader(VerticalHeader* item, int irow) {
        if (irow < m_logicalRowCount) {
            if (irow < realizedRowCount() - 1) {
                m_vheaderData.reserve((irow + 1) * 2);
                m_vheaderData.resize(irow + 1);
            }
            m_vheaderData[irow] = std::move(item);
            return true;
        }
        return false;
    }

    bool setVHeader(VerticalHeader&& item, int irow) {
        if (irow < m_logicalRowCount) {
            if (irow < realizedRowCount() - 1) {
                m_vheaderData.reserve((irow + 1) * 2);
                m_vheaderData.resize(irow + 1);
            }
            m_vheaderData[irow] = std::move(item);
            return true;
        }
        return false;
    }
#endif

};

}