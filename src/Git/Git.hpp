// Copyright (C) 2026  Mikołaj Staliński <mikistal45@gmail.com>
//
// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.
//
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU General Public License for more details.
//
// You should have received a copy of the GNU General Public License
// along with this program.  If not, see <https://www.gnu.org/licenses/>.

#ifndef Git_H
#define Git_H
#include "GitBlob.hpp"
#include <FileSystem/FileSystem.hpp>

struct Git : MathLib::FileSystem {
    [[nodiscard]] static MathLib::String HashToPath(const MathLib::String& hash);
    [[nodiscard]] static MathLib::String GetDefaultReference(MathLib::FileSystem& fs);

    Git(MathLib::Database& fs, const MathLib::String& rootHash);
    [[nodiscard]] virtual bool IsValid(void) const override;
    [[nodiscard]] virtual size_t OpenInternal(const MathLib::Sequence<char>& path, MathLib::OpenMode mode) override;
    [[nodiscard]] virtual bool Close(size_t file) override;
    [[nodiscard]] virtual size_t Read(size_t file, void* buffer, size_t size, size_t position) override;
    [[nodiscard]] virtual size_t Write(size_t file, const void* buffer, size_t size, size_t position) override;
    [[nodiscard]] virtual size_t GetSize(size_t file) override;
    [[nodiscard]] virtual MathLib::Array<MathLib::FileInfo> ReadDirectory(const MathLib::Sequence<char>& path) override;
    [[nodiscard]] virtual bool CreateDirectory(const MathLib::Sequence<char>& path, bool overwrite) override;
    [[nodiscard]] MathLib::String CreateBlob(const MathLib::Array<uint8_t>& data);
    [[nodiscard]] MathLib::String GetRootHash(void) const;
    [[nodiscard]] MathLib::String GetRootCommit(void) const;

    private:
    MathLib::String reference;
    MathLib::Array<MathLib::String> files;
    MathLib::Database& fs;
};

#endif