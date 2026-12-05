#include "CharBuffer.hpp"
#include "Memory.hpp"

namespace MathLib {
    CharBuffer::CharBuffer(void) {
        size = 1;
        buffer = new char[1];
        buffer[0] = '\0';
    }
    CharBuffer::CharBuffer(const char* str) {
        for (; str[size]; size++) {}
        buffer = new char[size + 1];
        MemoryCopy(str, buffer, size);
        buffer[size] = '\0';
    }
    CharBuffer::CharBuffer(const char* str, size_t size) {
        buffer = new char[size + 1];
        MemoryCopy(str, buffer, size);
        buffer[size] = '\0';
        this->size = size;
    }
    CharBuffer::CharBuffer(char chr) {
        buffer = new char[2];
        buffer[0] = chr;
        buffer[1] = '\0';
        size = 1;
    }
    bool CharBuffer::LessThanEqual(const CharBuffer& other) const {
        const size_t size1 = GetSize();
        const size_t size2 = other.GetSize();
        if (size1 < size2) return true;
        if (size1 > size2) return false;
        for (size_t i = 0; i < size1; i++) {
            if (AtUnsafe(i) < other.AtUnsafe(i)) return true;
            if (AtUnsafe(i) > other.AtUnsafe(i)) return false;
        }
        return true;
    }
    bool CharBuffer::Equals(const char* const& other) const {
        return *this == CharBuffer(other);
    }
    CharBuffer& CharBuffer::operator+=(const char* other) {
        size_t otherSize = 0;
        while (other[otherSize]) otherSize++;
        char* ptr = new char[size + otherSize + 1];
        if (!ptr) return *this;
        MemoryCopy(buffer, ptr, size);
        MemoryCopy(other, ptr + size, otherSize);
        size += otherSize;
        ptr[size] = '\0';
        delete [] buffer;
        buffer = ptr;
        return *this;
    }
    CharBuffer CharBuffer::operator+(const Sequence<char>& other) const {
        CharBuffer tmp = *this;
        tmp += other;
        return tmp;
    }
    CharBuffer CharBuffer::operator+(const char* other) const {
        CharBuffer tmp = *this;
        tmp += other;
        return tmp;
    }
    CharBuffer CharBuffer::operator+(char chr) const {
        CharBuffer tmp = *this;
        tmp += chr;
        return tmp;
    }
}