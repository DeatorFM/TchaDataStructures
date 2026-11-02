#pragma once
#define HorizontalHeader HeaderDataItem<100>
#define VerticalHeader HeaderDataItem<30>

#include <cstdint>
#include <concepts>
#include <vector>
#include <string>
#include <memory>

// Encapsulates the core data structure with Args being the standard argument to emplace 
// Cell must be able to take "Header"

namespace tchads {

template<uint32_t defaultSize>
struct HeaderDataItem {
    uint32_t size = defaultSize;
    std::unique_ptr<char8_t[]> text;

    // NEEDS MOVE AND COPY CONSTRUCTOR
};

// TODO: put concepts in seperate header file so they can be shared
template <typename CellItem>
concept CI = requires(CellItem cellItem) {
     { cellItem.height() } -> std::convertible_to<uint32_t>;
};

// ContiguousTableStruct places all CellItem objects in one contiguous array 
template<typename CellItem> 
class ContiguousTableStruct // 64b
{
protected:
    size_t m_logicalRowCount; // 8b
    size_t m_logicalColumnCount; // 8b
    std::vector<HeaderDataItem<100>> m_headerData; // 24b
    std::vector<CellItem> m_data;  // 24b

    int vectorIndex(const size_t irow, const size_t icolumn) const {
        if (irow < m_logicalRowCount && icolumn < m_logicalColumnCount)
            return irow * m_logicalColumnCount + icolumn - 1;
        return -1;
    }


public:
    ContiguousTableStruct(size_t rowCount, size_t columnCount) 
        : m_logicalRowCount(rowCount), m_logicalColumnCount(columnCount) {
            m_data = std::vector<ColumnVector<CellItem>>(rowCount * columnCount * 2);
            m_data.resize(rowCount * columnCount);
            m_headerData = std::vector<HeaderDataItem<100>>(columnCount * 2);
            m_headerData.resize(columnCount);

        }

    size_t rowCount() const {
        return m_logicalRowCount;
    }
    size_t columnCount() const {
        return m_logicalColumnCount;
    }

    void appendColumns(size_t incr) {
        const size_t oldColumnCount = m_logicalColumnCount;
        m_logicalColumnCount += incr;
        if (m_logicalRowCount * m_logicalColumnCount > m_data.capacity())
            m_data.reserve(m_data.capacity() + incr * m_logicalRowCount * 2);

        if (m_logicalColumnCount > m_headerData.capacity())
            m_headerData.reserve(m_headerData.capacity() + incr * 2);
        m_headerData.resize(m_logicalColumnCount);

        size_t counter = m_logicalRowCount;
        while (counter > 0) {
            for (size_t i = 0; i < incr; ++i)
                m_data.emplace(m_data.begin() + counter * oldColumnCount);
            --counter;
        }                
    }

    void appendRows(size_t incr) {
        m_logicalRowCount += incr;
        if (m_logicalRowCount * m_logicalColumnCount > m_data.capacity())
            m_data.reserve(m_data.capacity() + incr * m_logicalColumnCount * 2);
        
        m_data.resize(logicalRowCount * logicalColumnCount);
    }

    bool removeColumn(size_t icolumn) {
        if (icolumn < m_logicalColumnCount) {
            size_t count = m_logicalRowCount;
            do {
                --count;
                m_data.erase(m_data.begin() + count * m_logicalColumnCount + icolumn);
            } while (count > 0);
            m_headerData.erase(icolumn);
            --m_logicalColumnCount;
            return true;
        }
        return false;
    }

    bool removeRow(size_t irow) {
        if (irow < m_logicalRowCount) {
            m_data.erase(m_data.begin() + irow * m_logicalColumnCount, m_data.begin() + irow * m_logicalColumnCount + m_logicalColumnCount - 1);
            return true;
        }
        return false;
    }

    CellItem* at(size_t irow, size_t icolumn) const {
        if (irow < m_logicalRowCount && icolumn < m_logicalColumnCount) 
            return &m_data[irow * m_logicalColumnCount + icolumn];
        return nullptr;
    }

    HeaderDataItem* headerAt(size_t icolumn) const {
        if (icolumn < m_logicalColumnCount)
            return &m_headerData[icolumn];
        return nullptr;
    }   

    bool set(CellItem&& item, size_t irow, size_t icolumn) {
        if (irow < m_logicalRowCount && icolumn < m_logicalColumnCount) {
            m_data[irow * m_logicalColumnCount + icolumn] = std::move(item);
            return true;
        }
        return false;
    }

    bool set(CellItem item, size_t irow, size_t icolumn) {
        if (irow < m_logicalRowCount && icolumn < m_logicalColumnCount) {
            m_data[irow * m_logicalColumnCount + icolumn] = std::move(item);
            return true;
        }
        return false;
    }

    bool set(CellItem* item, size_t irow, size_t icolumn) {
        if (irow < m_logicalRowCount && icolumn < m_logicalColumnCount) {
            m_data[irow * m_logicalColumnCount + icolumn] = std::move(item);
            return true;
        }
        return false;
    }

    bool setHeader(HeaderDataItem* item, size_t icolumn) {
        if (icolumn < m_logicalColumnCount) {
            m_headerData[icolumn] = std::move(item);
            return true;
        }
        return false;
    }

    bool setHeader(HeaderDataItem item, size_t icolumn) {
        if (icolumn < m_logicalColumnCount) {
            m_headerData[icolumn] = std::move(item);
            return true;
        }
        return false;
    }

    bool setHeader(HeaderDataItem&& item, size_t icolumn) {
        if (icolumn < m_logicalColumnCount) {
            m_headerData[icolumn] = std::move(item);
            return true;
        }
        return false;
    }

    // ADD setHeader()

};

// Contiguous table struct but allocates and creates CellItem objects lazily only when an element at an existing index is changed
template<typename CellItem>
class LazyContiguousStruct : public ContiguousTableStruct<CellItem> {
    using CTS = ContiguousTableStruct<CellItem>;

private:
    size_t realizedRowCount() const {
        m_data.size() / realizedColumnCount();
    }

    size_t realizedColumnCount() const {
        return m_data.size % m_logicalColumnCount;
    }

    void fillHeader(size_t targetColumn) {}

    void fill(size_t targetRow, size_t targetColumn) {
        m_data.reserve(targetRow * targetColumn + targetColumn);

        // Fill columns
        if (realizedColumnCount() - 1 < targetColumn) {
            int counter = realizedRowCount();
            const int oldColumnCount = realizedColumnCount();
            const int incr = targetColumn + 1 - realizedColumnCount();

            while (counter > 0) {
                for (size_t i = 0; i < incr; ++i)
                    m_data.emplace(m_data.begin() + counter * oldColumnCount);
                --counter;
            }
            // m_headerData.reserve(targetColumn + 2);
            // m_headerData.resize(targetColumn + 1);
        } 

        if (realizedRowCount() - 1 < targetRow) {
            m_data.resize(targetRow++ * targetColumn++);
        }
    }

public:
    LazyContiguousStruct(size_t rowCount, size_t columnCount) 
        : m_logicalRowCount(rowCount), m_logicalColumnCount(columnCount) {
            m_data = std::vector<CellItem>();
        }

    void appendRows(size_t count) override {
        m_logicalRowCount += count;
    }

    void appendColumns(size_t count) override {
        m_logicalColumnCount += count;
    }

    CellItem* at(size_t irow, size_t icolumn) const {
        if (irow < m_logicalRowCount && icolumn < m_logicalColumnCount) {
            if (irow < realizedRowCount() && icolumn < realizedColumnCount()) {
                CellItem* item = new CellItem();
                return item;
            }
            CTS::at(item, irow, icolumn);
            
            return &m_data[irow * m_logicalColumnCount + icolumn];
        } 
        return nullptr;
    }

    HeaderDataItem* headerAt(size_t icolumn) const override {
        if (icolumn < m_logicalColumnCount) {
            if (icolumn < realizedColumnCount()) {
                HeaderDataItem* item = HeaderDataItem<100>();
                return item;
            }
            return &m_headerData[icolumn];
        }
        return nullptr;
    }

    bool set(CellItem item, size_t irow, size_t icolumn) override {
        if (irow < m_logicalRowCount && icolumn < m_logicalColumnCount) {
            if (realizedRowCount() - 1 < irow || realizedColumnCount() - 1 < icolumn) {
                fill(irow, icolumn);
            }
            return CTS::set(&&item, irow, icolumn);
        }
        return false;
    }

    bool set(CellItem&& item, size_t irow, size_t icolumn) override {
        if (irow < m_logicalRowCount && icolumn < m_logicalColumnCount) {
            if (realizedRowCount() - 1 < irow || realizedColumnCount() - 1 < icolumn) {
                fill(irow, icolumn);
            }
           return CTS::set(&&item, irow, icolumn);
        } 
        return false;
    }

    bool set(CellItem* item, size_t irow, size_t icolumn) override {
        if (irow < m_logicalRowCount && icolumn < m_logicalColumnCount) {
            if (realizedRowCount() - 1 < irow || realizedColumnCount() - 1 < icolumn) {
                fill(irow, icolumn);
            }
            return CTS::set(&&item, irow, icolumn);
        }
        return false;
    }
};

} // namespace "tchds" end