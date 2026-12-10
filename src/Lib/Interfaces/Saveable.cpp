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

#include "Saveable.hpp"
#include "FileSystem/File.hpp"
#include "Interfaces/Sequence/ByteArray.hpp"
#include "Interfaces/Sequence/SequenceReadable.hpp"

namespace MathLib {
    bool Saveable::SaveFromPath(FileSystem& fileSystem, const Sequence<char>& path) const {
        File file = fileSystem.Open(path, OpenMode::Write);
        return file.Exists() && Save(file);
    }
    bool Saveable::SaveFromPath(FileSystem* fileSystem, const Sequence<char>& path) const {
        return fileSystem && SaveFromPath(*fileSystem, path);
    }
    bool Saveable::SaveFromDatabase(Database& database, const Sequence<char>& path) const {
        ByteArray data;
        return Save(data) && database.CreateRecord(path, data);
    }
    bool Saveable::SaveFromDatabase(Database* database, const Sequence<char>& path) const {
        return database && SaveFromDatabase(*database, path);
    }
    bool Saveable::LoadFromPath(FileSystem& fileSystem, const Sequence<char>& path) {
        File file = fileSystem.Open(path, OpenMode::Read);
        return file.Exists() && Load(file);
    }
    bool Saveable::LoadFromPath(FileSystem* fileSystem, const Sequence<char>& path) {
        return fileSystem && LoadFromPath(*fileSystem, path);
    }
    bool Saveable::LoadFromDatabase(Database& database, const Sequence<char>& path) {
        ByteArray array = database.Read(path);
        return Load(array);
    }
    bool Saveable::LoadFromDatabase(Database* database, const Sequence<char>& path) {
        return database && LoadFromDatabase(*database, path);
    }
    bool Saveable::LoadFromSequence(const Sequence<uint8_t>& sequence) {
        SequenceReadable readable = sequence;
        return Load(readable);
    }
}