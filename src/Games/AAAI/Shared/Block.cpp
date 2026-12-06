#include "Block.hpp"

Block::Block(void) : path(), x(SIZE_MAX), y(SIZE_MAX) {}
Block::Block(ssize_t x, ssize_t y) : path(), x(x), y(y) {}
Block::Block(const MathLib::SingleTypePair<ssize_t>& position) : path(), x(position.first), y(position.second) {}
Block::Block(const MathLib::String& path, ssize_t x, ssize_t y) : path(path), x(x), y(y) {}
bool Block::LessThanEqual(const Block& other) const {
    return x < other.x || (x == other.x && y <= other.y);
}
bool Block::Save(MathLib::Writable& file) const {
    return file.Write<ssize_t>(x) && file.Write<ssize_t>(y) && file.Puts(path) + file.Write<char>('\0');
}
bool Block::Load(MathLib::Readable& file) {
    if (!file.Read<ssize_t>(x) || !file.Read<ssize_t>(y)) return false;
    path = file.ReadUntil('\0');
    return true;
}