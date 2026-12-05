#ifndef MathLib_CharBuffer_H
#define MathLib_CharBuffer_H
#include "Buffer.hpp"
#include "Interfaces/Orderable.hpp"

namespace MathLib {
    struct CharBuffer;
    struct CharBuffer : Buffer<char>, Orderable<CharBuffer>, Comparable<const char*> {
        using Sequence<char>::operator==;
        using Sequence<char>::operator!=;
        using Comparable<const char*>::operator==;
        using Comparable<const char*>::operator!=;
        using Collection<char>::operator+=;
        CharBuffer(void);
        CharBuffer(const char* str);
        CharBuffer(const char* str, size_t size);
        CharBuffer(char chr);
        [[nodiscard]] virtual bool LessThanEqual(const CharBuffer& other) const override;
        [[nodiscard]] virtual bool Equals(const char* const& other) const override;
        CharBuffer& operator+=(const char* other);
        [[nodiscard]] CharBuffer operator+(const Sequence<char>& other) const;
        [[nodiscard]] CharBuffer operator+(const char* other) const;
        [[nodiscard]] CharBuffer operator+(char chr) const;
    };
}

#endif