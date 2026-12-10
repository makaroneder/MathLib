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

#include "FileSystemInfo.hpp"

FileSystemInfo::FileSystemInfo(void) : name(), fs(nullptr) {}
FileSystemInfo::FileSystemInfo(MathLib::FileSystem* fs, const MathLib::String& name) : name(name), fs(fs) {}
MathLib::FileSystem* FileSystemInfo::ReleaseFileSystem(void) {
    MathLib::FileSystem* const ret = fs;
    fs = nullptr;
    return ret;
}
bool FileSystemInfo::IsValid(void) const {
    return fs->IsValid();
}
size_t FileSystemInfo::OpenInternal(const MathLib::Sequence<char>& path, MathLib::OpenMode mode) {
    return fs->OpenInternal(path, mode);
}
bool FileSystemInfo::Close(size_t file) {
    return fs->Close(file);
}
size_t FileSystemInfo::Read(size_t file, void* buffer, size_t size, size_t position) {
    return fs->Read(file, buffer, size, position);
}
size_t FileSystemInfo::Write(size_t file, const void* buffer, size_t size, size_t position) {
    return fs->Write(file, buffer, size, position);
}
size_t FileSystemInfo::GetSize(size_t file) {
    return fs->GetSize(file);
}
MathLib::Array<MathLib::FileInfo> FileSystemInfo::ReadDirectory(const MathLib::Sequence<char>& path) {
    return fs->ReadDirectory(path);
}
bool FileSystemInfo::CreateDirectory(const MathLib::Sequence<char>& path, bool overwrite) {
    return fs->CreateDirectory(path, overwrite);
}
bool FileSystemInfo::Equals(const FileSystemInfo& other) const {
    return name == other.name;
}