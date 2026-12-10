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
