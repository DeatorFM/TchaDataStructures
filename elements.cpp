#include <algorithm>
#include "elements.h"

Size BaseElement::itemSize() const {
    return m_itemSize;
}

void BaseElement::setItemSize(uint32_t width, uint32_t height) {
    m_itemSize = Size{width, height};
}

uint32_t BaseElement::width() const {
    return m_itemSize.width;
}

uint32_t BaseElement::height() const {
    return m_itemSize.height;
}


TextElement::TextElement() : m_text(std::u8string()) {}

TextElement::TextElement(std::u8string&& text) : m_text(text) {
    recalculateSize(1);
}

TextElement::TextElement(const TextElement& other) {
    m_text = other.m_text;
}

const std::u8string& TextElement::text() const {
    return m_text;
}

void TextElement::recalculateSize(uint32_t width) {
    size_t count = m_text.length();
    uint32_t height = count / width + std::count(m_text.begin(), m_text.end(), u8"\n") + 1;
    TextElement::setItemSize(width, height);
}