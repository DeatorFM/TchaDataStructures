#pragma once

#include <string>
#include <variant>
#include <cstdint>

struct Size {
    uint32_t width;
    uint32_t height;
};

class BaseElement {
private:
    Size m_itemSize = {0, 0};

public:
    virtual ~BaseElement();
    virtual void recalculateSize(uint32_t width);
    Size itemSize() const;
    void setItemSize(uint32_t width, uint32_t height);
    uint32_t width() const;
    uint32_t height() const;

};

class TextElement : public BaseElement {
private:
    std::u8string m_text;

public:
    TextElement();
    TextElement(std::u8string&& text);
    TextElement(const TextElement& other);
    const std::u8string& text() const;
    void recalculateSize(uint32_t width) override;
};

using Element = std::variant<BaseElement, TextElement>;