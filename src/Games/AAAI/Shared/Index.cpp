#include "Index.hpp"

Index::Index(void) : path(), positions() {}
Index::Index(const MathLib::String& path) : path(path), positions() {}
Index::Index(const MathLib::String& path, const MathLib::SingleTypePair<ssize_t>& position) : path(path), positions(MathLib::MakeArray<MathLib::SingleTypePair<ssize_t>>(position)) {}
Index::Index(const MathLib::String& path, const MathLib::Array<MathLib::SingleTypePair<ssize_t>>& positions) : path(path), positions(positions) {}
bool Index::LessThanEqual(const Index& other) const {
    return path.LessThanEqual(other.path);
}
bool Index::Save(MathLib::Writable& file) const {
    if (!(file.Puts(path) && file.Write<char>('\0') && file.Write<size_t>(positions.GetSize()))) return false;
    for (const MathLib::SingleTypePair<ssize_t>& pos : positions)
        if (!(file.Write<ssize_t>(pos.first) && file.Write<ssize_t>(pos.second))) return false;
    return true;
}
bool Index::Load(MathLib::Readable& file) {
    path = file.ReadUntil('\0');
    size_t size = 0;
    if (!file.Read<size_t>(size)) return false;
    positions = size;
    for (MathLib::SingleTypePair<ssize_t>& pos : positions)
        if (!(file.Read<ssize_t>(pos.first) && file.Read<ssize_t>(pos.second))) return false;
    return true;
}