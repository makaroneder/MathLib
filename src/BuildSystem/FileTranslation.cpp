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

#include "FileTranslation.hpp"

FileTranslation::FileTranslation(const MathLib::Sequence<char>& inputFormat, const MathLib::Sequence<char>& outputFormat, const MathLib::Sequence<char>& sources) : inputFormat(MathLib::CollectionToString(inputFormat)), outputFormat(MathLib::CollectionToString(outputFormat)), sources(MathLib::CollectionToString(sources)) {}
bool FileTranslation::operator==(const FileTranslation& other) const {
    return inputFormat == other.inputFormat && outputFormat == other.outputFormat && sources == other.sources;
}
bool FileTranslation::operator!=(const FileTranslation& other) const {
    return !(*this == other);
}