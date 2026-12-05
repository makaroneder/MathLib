#ifndef Freestanding
#include "HostString.hpp"

namespace MathLib {
    HostString::HostString(void) {}
    HostString::HostString(const char* str) : string(str) {}
    HostString::HostString(const char* str, size_t size) : string(str, size) {}
    HostString::HostString(const std::string& str) : string(str) {}
    HostString::HostString(char chr) : string(1, chr) {}
    bool HostString::Add(const char& val) {
        string += val;
        return true;
    }
    bool HostString::Reset(void) {
        string.clear();
        return true;
    }
    size_t HostString::GetSize(void) const {
        return string.size();
    }
    char* HostString::GetValue(void) {
        return string.data();
    }
    const char* HostString::GetValue(void) const {
        return string.c_str();
    }
    bool HostString::LessThanEqual(const HostString& other) const {
        const size_t size1 = GetSize();
        const size_t size2 = other.GetSize();
        if (size1 < size2) return true;
        if (size1 > size2) return false;
        for (size_t i = 0; i < size1; i++) {
            if (string[i] < other.string[i]) return true;
            if (string[i] > other.string[i]) return false;
        }
        return true;
    }
    bool HostString::Equals(const char* const& other) const {
        return string == other;
    }
    std::string HostString::ToStdString(void) const {
        return string;
    }
    HostString& HostString::operator+=(const char* other) {
        string += other;
        return *this;
    }
    HostString HostString::operator+(const Sequence<char>& other) const {
        HostString tmp = string;
        tmp += other;
        return tmp;
    }
    HostString HostString::operator+(const char* other) const {
        HostString tmp = string;
        tmp += other;
        return tmp;
    }
    HostString HostString::operator+(char chr) const {
        HostString tmp = string;
        tmp += chr;
        return tmp;
    }
}

#endif