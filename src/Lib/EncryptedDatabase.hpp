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

#ifndef MathLib_EncryptedDatabase_H
#define MathLib_EncryptedDatabase_H
#include "Database.hpp"
#include "Cryptography/ReadableCipher.hpp"

namespace MathLib {
    struct EncryptedDatabase : Database {
        EncryptedDatabase(Database& base, const ReadableCipher& cipher, const CipherKey& key);
        [[nodiscard]] virtual bool CreateRecord(const Sequence<char>& path, const Sequence<uint8_t>& data) override;
        [[nodiscard]] virtual Array<uint8_t> Read(const Sequence<char>& path) override;
        [[nodiscard]] virtual bool Overwrite(const Sequence<char>& path, const void* buffer, size_t size, size_t position) override;

        private:
        CipherKey key;
        Database& base;
        const ReadableCipher& cipher;
    };
}

#endif