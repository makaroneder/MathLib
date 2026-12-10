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

#include "SystemCallFileSystem.hpp"
#include "SystemCall.hpp"
#include <OpenSystemCallData.hpp>
#include <ReadWriteSystemCallData.hpp>

bool SystemCallFileSystem::IsValid(void) const {
    return true;
}
size_t SystemCallFileSystem::OpenInternal(const MathLib::Sequence<char>& path, MathLib::OpenMode mode) {
    const size_t size = path.GetSize();
    char buff[size + 1];
    for (size_t i = 0; i < size; i++) buff[i] = path.AtUnsafe(i);
    buff[size] = '\0';
    return PerformSystemCall<OpenSystemCallData>(SystemCall::OpenFile, OpenSystemCallData(buff, mode == MathLib::OpenMode::Write));
}
bool SystemCallFileSystem::Close(size_t file) {
    return PerformSystemCall<uint64_t>(SystemCall::CloseFile, file);
}
size_t SystemCallFileSystem::Read(size_t file, void* buffer, size_t size, size_t position) {
    return PerformSystemCall<ReadWriteSystemCallData>(SystemCall::ReadFile, ReadWriteSystemCallData(file, (uint64_t)buffer, size, position));
}
size_t SystemCallFileSystem::Write(size_t file, const void* buffer, size_t size, size_t position) {
    return PerformSystemCall<ReadWriteSystemCallData>(SystemCall::WriteFile, ReadWriteSystemCallData(file, (uint64_t)buffer, size, position));
}
size_t SystemCallFileSystem::GetSize(size_t file) {
    return PerformSystemCall<uint64_t>(SystemCall::GetSizeOfFile, file);
}
MathLib::Array<MathLib::FileInfo> SystemCallFileSystem::ReadDirectory(const MathLib::Sequence<char>& path) {
    // TODO:
    (void)path;
    return MathLib::Array<MathLib::FileInfo>();
}
bool SystemCallFileSystem::CreateDirectory(const MathLib::Sequence<char>& path, bool overwrite) {
    // TODO:
    (void)path;
    (void)overwrite;
    return false;
}