template<typename CellItem>
    requires CI<CellItem>
class ColumnVector {
private:
    HeaderDataItem m_headerItem;
    std::vector<size_t> m_slot;
    std::vector<CellItem> m_cells;

public:
    ColumnVector(H header, size_t capacity) : m_headerItem(header), m_capacity(capacity) {
        m_data = new C[capacity];
    }

    bool set(CellItem&& cell, size_t irow);
    CellItem* at(size_t irow);
};