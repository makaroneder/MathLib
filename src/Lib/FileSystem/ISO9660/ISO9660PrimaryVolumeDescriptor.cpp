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

#include "ISO9660PrimaryVolumeDescriptor.hpp"

namespace MathLib {
    ISO9660PrimaryVolumeDescriptor::ISO9660PrimaryVolumeDescriptor(void) : ISO9660VolumeDescriptor(), reserved1(0), systemIdentifier(), volumeIdentifier(), reserved2(0), sectors(), sizeOfSet(), volumeNumber(), bytesPerSector(), bytesPerPathTable(), pathTable(), root(), volumeSetIdentifier(), publisherIdentifier(), dataPreparerIdentifier(), applicationIdentifier(), copyrightPath(), abstractPath(), bibliographicPath(), creationDate(), modificationDate(), expirationDate(), effectiveDate(), fileStructureVersion(0), reserved4(0), osSpecific(), reserved5() {}
    bool ISO9660PrimaryVolumeDescriptor::IsValid(void) const {
        return ISO9660VolumeDescriptor::IsValid() && type == Type::PrimaryVolumeDescriptor && bytesPerSector.little == 2048;
    }
}