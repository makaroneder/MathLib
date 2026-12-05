#ifndef Index_H
#define Index_H
#include <Interfaces/Saveable.hpp>
#include <SingleTypePair.hpp>

struct Index;
struct Index : MathLib::Orderable<Index>, MathLib::Saveable {
    MathLib::String path;
    MathLib::Array<MathLib::SingleTypePair<ssize_t>> positions;

    Index(void);
    Index(const MathLib::String& path);
    Index(const MathLib::String& path, const MathLib::SingleTypePair<ssize_t>& position);
    Index(const MathLib::String& path, const MathLib::Array<MathLib::SingleTypePair<ssize_t>>& positions);
    [[nodiscard]] virtual bool LessThanEqual(const Index& other) const override;
    [[nodiscard]] virtual bool Save(MathLib::Writable& file) const override;
    [[nodiscard]] virtual bool Load(MathLib::Readable& file) override;
};

#endif