#pragma once

#include <vector>
#include <memory>
#include <string>
#include <algorithm>

namespace tchads {

template<uint32_t defaultSize>
struct HeaderDataItem {
    uint32_t size = defaultSize;
    std::unique_ptr<char8_t[]> text;

    HeaderDataItem() {}

    HeaderDataItem(const HeaderDataItem& other) {
        size = other.size;
        if (other.text) {
            size_t len = std::char_traits<char8_t>::length(other.text.get()) + 1;
            text = std::make_unique<char8_t[]>(len);
            std::copy(other.text.get(), other.text.get() + len, text.get());
        }
    }

    HeaderDataItem(HeaderDataItem&& other) noexcept 
        : size(other.size), text(std::move(other.text))
    {
        other.size = 0;
    }

    HeaderDataItem& operator=(const HeaderDataItem& other) {
        size = other.size;
        if (this != &other) {
            size_t len = std::char_traits<char8_t>::length(other.text.get()) + 1;
            text = std::make_unique<char8_t[]>(len);
            std::copy(other.text.get(), other.text.get() + len, text.get());
        } else {
            text.reset();
        }
        return *this;
    }

    HeaderDataItem& operator=(HeaderDataItem&& other) noexcept {
        size = other.size;
        text = std::move(other.text);
        other.size = 0;
        return *this; 
    }
};

using HorizontalHeader = HeaderDataItem<100>;
using VerticalHeader = HeaderDataItem<30>;

struct Trindex {
    const size_t trow;
    const size_t tcolumn;
    const size_t crow;
};

template<typename E>
class CellItem {
private:
    uint32_t m_height;
    std::vector<E> m_data;

public:
    CellItem() {
        m_data = std::vector<E>(4);
    }

    CellItem(CellItem& other) {
        m_data = other.m_data;
    }

    CellItem(CellItem&& other) {
        m_data = other.m_data;

        other.m_data = std::vector<E>();
    }

    size_t rowCount() const {
        return m_data.size();
    }

    uint32_t height() const {
        return m_height;
    }

    template <typename... Args>
    void append(Args&&... args) {
        if (rowCount() + 1 > m_data.capacity()) 
            m_data.reserve(m_data.capacity() + 4);
        m_data.emplace_back(std::forward<Args>(args)...);
    }

    void append(E&& element) {
        m_data.push_back(element);
    }

    bool remove(const size_t index) {
        if (index < rowCount()) {
            m_data.erase(m_data.begin() + index);
            return true;
        }
        return false;
    }

    E* at(int index) {
        if (index < rowCount()) 
            return &m_data[index];
        return nullptr;
    }
};

} // namespace end