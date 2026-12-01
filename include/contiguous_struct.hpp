#pragma once

#include <vector>
#include "shared_structs.hpp"

// Encapsulates the core data structure with Args being the standard argument to emplace 
// Having HORIZONTAL_HEADER and VERTICAL_HEADER enabled as compiler srguments adds vectors for headers

namespace tchads {

// ContiguousTableStruct places all CellItem objects in one contiguous array 

template<typename CellItem> 
class ContiguousTableStruct // 64b
{
protected:
    size_t m_logicalRowCount; // 8b
    size_t m_logicalColumnCount; // 8b

#ifdef HORIZONTAL_HEADER
    std::vector<tchads::HorizontalHeader> m_hheaderData; // 24b
#endif

#ifdef VERTICAL_HEADER
    std::vector<tchads::VerticalHeader> m_vheaderData; // 24b
#endif

    std::vector<CellItem> m_data;  // 24b

    int vectorIndex(const int irow, const int icolumn) const {
        if (irow < m_logicalRowCount && icolumn < m_logicalColumnCount)
            return irow * m_logicalColumnCount + icolumn;
        return -1;
    }


public:
    ContiguousTableStruct(size_t rowCount, size_t columnCount) 
        : m_logicalRowCount(rowCount), m_logicalColumnCount(columnCount) {
            m_data = std::vector<CellItem>(rowCount * columnCount * 2);
            m_data.resize(rowCount * columnCount);

#ifdef HORIZONTAL_HEADER
            m_hheaderData = std::vector<tchads::HorizontalHeader>(columnCount * 2);
            m_hheaderData.resize(rowCount);
#endif

#ifdef VERTICAL_HEADER
            m_vheaderData = std::vector<tchads::VerticalHeader>(rowCount * 2);
            m_vheaderData.resize(rowCount);
#endif

        }

    size_t rowCount() const {
        return m_logicalRowCount;
    }
    size_t columnCount() const {
        return m_logicalColumnCount;
    }

    size_t itemCount() const {
        return m_data.size();
    }

    void appendColumns(size_t incr) {
        const size_t oldColumnCount = m_logicalColumnCount;
        m_logicalColumnCount += incr;
        if (m_logicalRowCount * m_logicalColumnCount > m_data.capacity())
            m_data.reserve(m_data.capacity() + incr * m_logicalRowCount * 2);

#ifdef HORIZONTAL_HEADER
        if (m_logicalColumnCount > m_hheaderData.capacity())
            m_hheaderData.reserve(m_hheaderData.capacity() + incr * 2);
        m_hheaderData.resize(m_logicalColumnCount);
#endif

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

#ifdef VERTICAL_HEADER
        if (m_logicalRowCount > m_vheaderData.capacity())
            m_vheaderData.reserve(m_vheaderData.capacity() + incr * 2);
        m_vheaderData.resize(m_logicalRowCount);
#endif
        
        m_data.resize(m_logicalRowCount * m_logicalColumnCount);
    }

    bool removeColumn(int icolumn) {
        if (icolumn < m_logicalColumnCount) {
            size_t count = m_logicalRowCount;
            do {
                --count;
                m_data.erase(m_data.begin() + count * m_logicalColumnCount + icolumn);
            } while (count > 0);

#ifdef HORIZONTAL_HEADER
            m_hheaderData.erase(m_hheaderData.begin() + icolumn);
#endif

            --m_logicalColumnCount;
            return true;
        }
        return false;
    }

    bool removeRow(int irow) {
        if (irow < m_logicalRowCount) {
            m_data.erase(m_data.begin() + irow * m_logicalColumnCount, m_data.begin() + irow * m_logicalColumnCount + m_logicalColumnCount);
#ifdef VERTICAL_HEADER
            m_vheaderData.erase(m_vheaderData.begin() + irow);
#endif
            --m_logicalRowCount;
            return true;
        }
        return false;
    }

    const CellItem* at(int irow, int icolumn) const {
        if (irow < m_logicalRowCount && icolumn < m_logicalColumnCount) 
            return &m_data[irow * m_logicalColumnCount + icolumn];
        return nullptr;
    }

    bool set(CellItem&& item, int irow, int icolumn) {
        if (irow < m_logicalRowCount && icolumn < m_logicalColumnCount) {
            m_data[irow * m_logicalColumnCount + icolumn] = std::move(item);
            return true;
        }
        return false;
    }

    bool set(CellItem item, int irow, int icolumn) {
        if (irow < m_logicalRowCount && icolumn < m_logicalColumnCount) {
            m_data[irow * m_logicalColumnCount + icolumn] = std::move(item);
            return true;
        }
        return false;
    }

    bool set(CellItem* item, int irow, int icolumn) {
        if (irow < m_logicalRowCount && icolumn < m_logicalColumnCount) {
            m_data[irow * m_logicalColumnCount + icolumn] = std::move(item);
            return true;
        }
        return false;
    }

#ifdef HORIZONTAL_HEADER
    const tchads::HorizontalHeader* hheaderAt(int icolumn) const {
        if (icolumn < m_logicalColumnCount)
            return &m_hheaderData[icolumn];
        return nullptr;
    }

    bool setHHeader(tchads::HorizontalHeader* item, int icolumn) {
        if (icolumn < m_logicalColumnCount) {
            m_hheaderData[icolumn] = std::move(item);
            return true;
        }
        return false;
    }

    bool setHHeader(tchads::HorizontalHeader item, int icolumn) {
        if (icolumn < m_logicalColumnCount) {
            m_hheaderData[icolumn] = std::move(item);
            return true;
        }
        return false;
    }

    bool setHHeader(tchads::HorizontalHeader& item, int icolumn) {
        if (icolumn < m_logicalColumnCount) {
            m_hheaderData[icolumn] = std::move(item);
            return true;
        }
        return false;
    }
#endif

#ifdef VERTICAL_HEADER
    const tchads::VerticalHeader* vheaderAt(int irow) const {
            if (irow < m_logicalRowCount)
                return &m_vheaderData[irow];
            return nullptr;
    }

    bool setVHeader(tchads::VerticalHeader* item, int irow) {
        if (irow < m_logicalRowCount) {
            m_vheaderData[irow] = std::move(item);
            return true;
        }
        return false;
    }

    bool setVHeader(tchads::VerticalHeader item, int irow) {
        if (irow < m_logicalRowCount) {
            m_vheaderData[irow] = std::move(item);
            return true;
        }
        return false;
    }

    bool setVHeader(tchads::VerticalHeader& item, int irow) {
        if (irow < m_logicalRowCount) {
            m_vheaderData[irow] = std::move(item);
            return true;
        }
        return false;
    }
#endif
};

// Contiguous table struct but allocates and creates CellItem objects lazily only when an element at an existing index is changed
template<typename CellItem>
class LazyContiguousStruct : public ContiguousTableStruct<CellItem> {
    using CTS = ContiguousTableStruct<CellItem>;
    using CTS::m_logicalRowCount;
    using CTS::m_logicalColumnCount;
    using CTS::m_data;

#ifdef HORIZONTAL_HEADER
    using CTS::m_hheaderData;
#endif

#ifdef VERTICAL_HEADER
    using CTS::m_vheaderData;
#endif


private:
    size_t realizedColumnCount() const {
        return m_data.size() % m_logicalColumnCount;
    }

    size_t realizedRowCount() const {
        return m_data.size() / realizedColumnCount();
    }

#ifdef HORIZONTAL_HEADER
    size_t realizedHHeaderCount() const {
        return m_hheaderData.size();
    }

    void fillHHeader(int targetColumn) {
        m_hheaderData.resize(targetColumn + 1);
    }
#endif

#ifdef VERTICAL_HEADER
    size_t realizedVHeaderCount() const {
        return m_vheaderData.size();
    }

    void fillVHeader(int targetRow) {
        m_vheaderData.resize(targetRow + 1);
    }
#endif

    void fill(int targetRow, int targetColumn) {
        m_data.reserve(targetRow * targetColumn + targetColumn);

        // Fill columns
        if (realizedColumnCount() - 1 < targetColumn) {
            int counter = realizedRowCount();
            const int oldColumnCount = realizedColumnCount();
            const int incr = targetColumn + 1 - realizedColumnCount();

            while (counter > 0) {
                for (int i = 0; i < incr; ++i)
                    m_data.emplace(m_data.begin() + counter * oldColumnCount);
                --counter;
            }
        } 

        if (realizedRowCount() - 1 < targetRow) {
            m_data.resize(targetRow++ * targetColumn++);
        }
    }

public:
    LazyContiguousStruct(size_t rowCount, size_t columnCount) 
        : CTS(0, 0) {
            m_logicalRowCount = rowCount;
            m_logicalColumnCount = columnCount;
        }

    void appendRows(size_t count) {
        m_logicalRowCount += count;
    }

    void appendColumns(size_t count) {
        m_logicalColumnCount += count;
    }

    bool removeRow(int irow) {
        if (irow < m_logicalRowCount) {
            if (irow + 1 > realizedRowCount())
                --m_logicalRowCount;
            else
                m_data.erase(m_data.begin() + irow * m_logicalColumnCount, m_data.begin() + irow * m_logicalColumnCount + m_logicalColumnCount - 1);

#ifdef VERTICAL_HEADER
            if (irow + 1 > realizedVHeaderCount())
                m_vheaderData.erase(irow);
#endif
            return true;
        }
        return false;
    }

    bool removeColumn(int icolumn) {
        if (icolumn < m_logicalColumnCount) {
            if (icolumn < realizedColumnCount()) {
                size_t count = m_logicalRowCount;
                do {
                    --count;
                    m_data.erase(m_data.begin() + count * m_logicalColumnCount + icolumn);
                } while (count > 0);
            }

#ifdef HORIZONTAL_HEADER
            if (icolumn + 1 > realizedHHeaderCount())
                m_hheaderData.erase(icolumn);
#endif

            --m_logicalColumnCount;
            return true;
        }
        return false;
    }

    const CellItem* at(int irow, int icolumn) const {
        if (irow < m_logicalRowCount && icolumn < m_logicalColumnCount) {
            if (irow < realizedRowCount() && icolumn < realizedColumnCount()) {
                CellItem* item = new CellItem();
                return item;
            }
            return CTS::at(irow, icolumn);
        } 
        return nullptr;
    }

    bool set(CellItem item, int irow, int icolumn) {
        if (irow < m_logicalRowCount && icolumn < m_logicalColumnCount) {
            if (realizedRowCount() - 1 < irow || realizedColumnCount() - 1 < icolumn) {
                fill(irow, icolumn);
            }
            return CTS::set(item, irow, icolumn);
        }
        return false;
    }

    bool set(CellItem&& item, int irow, int icolumn) {
        if (irow < m_logicalRowCount && icolumn < m_logicalColumnCount) {
            if (realizedRowCount() - 1 < irow || realizedColumnCount() - 1 < icolumn) {
                fill(irow, icolumn);
            }
           return CTS::set(item, irow, icolumn);
        } 
        return false;
    }

    bool set(CellItem* item, int irow, int icolumn) {
        if (irow < m_logicalRowCount && icolumn < m_logicalColumnCount) {
            if (realizedRowCount() - 1 < irow || realizedColumnCount() - 1 < icolumn) 
                fill(irow, icolumn);
            return CTS::set(item, irow, icolumn);
        }
        return false;
    }

#ifdef HORIZONTAL_HEADER
    const tchads::HorizontalHeader* hheaderAt(int icolumn) const {
        if (icolumn < m_logicalColumnCount) {
            if (icolumn < realizedColumnCount()) {
                tchads::HorizontalHeader* item = new tchads::HorizontalHeader();
                return item;
            }
            return &m_hheaderData[icolumn];
        }
        return nullptr;
    }

    bool setHHeader(tchads::HorizontalHeader* item, int icolumn) {
        if (icolumn < m_logicalColumnCount) {
            if (realizedHHeaderCount() - 1 < icolumn) 
                fillHHeader(icolumn);
            return CTS::setHHeader(item, icolumn);
        }
        return false;
    }

    bool setHHeader(tchads::HorizontalHeader item, int icolumn) {
        if (icolumn < m_logicalColumnCount) {
            if (realizedHHeaderCount() - 1 < icolumn) 
                fillHHeader(icolumn);
            return CTS::setHHeader(item, icolumn);
        }
        return false;
    }

    bool setHHeader(tchads::HorizontalHeader&& item, int icolumn) {
        if (icolumn < m_logicalColumnCount) {
            if (realizedHHeaderCount() - 1 < icolumn) 
                fillHHeader(icolumn);
            return CTS::setHHeader(item, icolumn);
        }
        return false;
    }
#endif

#ifdef VERTICAL_HEADER
    const tchads::VerticalHeader* vheaderAt(int irow) const {
        if (irow < m_logicalRowCount) {
            if (irow < realizedColumnCount()) {
                tchads::VerticalHeader* item = new tchads::VerticalHeader();
                return item;
            }
            return &m_vheaderData[irow];
        }
        return nullptr;
    }

    bool setVHeader(tchads::VerticalHeader* item, int irow) {
        if (irow < m_logicalRowCount) {
            if (realizedVHeaderCount() - 1 < irow) 
                fillVHeader(irow);
            return CTS::setVHeader(item, irow);
        }
        return false;
    }

    bool setVHeader(tchads::VerticalHeader item, int irow) {
        if (irow < m_logicalRowCount) {
            if (realizedVHeaderCount() - 1 < irow) 
                fillVHeader(irow);
            return CTS::setVHeader(item, irow);
        }
        return false;
    }

    bool setVHeader(tchads::VerticalHeader&& item, int irow) {
        if (irow < m_logicalRowCount) {
            if (realizedVHeaderCount() - 1 < irow) 
                fillVHeader(irow);
            return CTS::setVHeader(item, irow);
        }
        return false;
    }
#endif
};

} // namespace "tchads" end