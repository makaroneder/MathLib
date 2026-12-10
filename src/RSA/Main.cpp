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

#include <Cryptography/Cipher/RSAPKCS1v1v5.hpp>
#include <FileSystem/FileSystem.hpp>
#include <DER/DER.hpp>
#include <iostream>

void Main(int argc, char** argv, MathLib::FileSystem& fs) {
    if (argc < 2) MathLib::Panic("Usage: "_M + argv[0] + " <RSA private key>");
    MathLib::CipherKey publicKey;
    MathLib::CipherKey privateKey;
    if (true) {
        MathLib::DERTerm keyWrapper;
        if (!MathLib::ParseDERFromPEM(keyWrapper, fs.Open(MathLib::String(argv[1]), MathLib::OpenMode::Read).ReadUntil('\0'), "PRIVATE KEY", 0)) MathLib::Panic("Failed to load key");
        if (keyWrapper.type != MathLib::DERTerm::Type::Sequence) MathLib::Panic("Failed to load key");
        const size_t size = keyWrapper.children.GetSize();
        if (size < 2) MathLib::Panic("Failed to load key");
        if (keyWrapper.children.AtUnsafe(size - 2).type != MathLib::DERTerm::Type::Sequence) MathLib::Panic("Failed to load key");
        if (keyWrapper.children.AtUnsafe(size - 2).children.IsEmpty()) MathLib::Panic("Failed to load key");
        if (keyWrapper.children.AtUnsafe(size - 2).children.At(0).value != MathLib::Array<uint8_t>((const uint8_t*)"1.2.840.113549.1.1.1", 20)) MathLib::Panic("Failed to load key");
        if (keyWrapper.children.AtUnsafe(size - 1).type != MathLib::DERTerm::Type::ByteArray) MathLib::Panic("Failed to load key");
        MathLib::DERTerm key;
        if (!MathLib::ParseDERFromSequence(key, keyWrapper.children.AtUnsafe(size - 1).value)) MathLib::Panic("Failed to load key");
        if (key.type != MathLib::DERTerm::Type::Sequence) MathLib::Panic("Failed to load key");
        if (key.children.GetSize() < 4) MathLib::Panic("Failed to load key");
        for (uint8_t i = 0; i < 4; i++)
            if (key.children.AtUnsafe(i).type != MathLib::DERTerm::Type::Integer) MathLib::Panic("Failed to load key");
        if (key.children.AtUnsafe(0).value.GetSize() != 1) MathLib::Panic("Failed to load key");
        if (key.children.AtUnsafe(0).value.AtUnsafe(0)) MathLib::Panic("Failed to load key");
        publicKey = MathLib::MakeArray<MathLib::CipherKey>(key.children.AtUnsafe(1).value, key.children.AtUnsafe(2).value);
        privateKey = MathLib::MakeArray<MathLib::CipherKey>(key.children.AtUnsafe(1).value, key.children.AtUnsafe(3).value);
    }
    // TODO: Test after implementing faster divison algorithm
    MathLib::RSAPKCS1v1v5 rsa;
    std::cout << "Public key: " << publicKey << std::endl;
    std::cout << "Private key: " << privateKey << std::endl;
    const MathLib::Array<uint8_t> message = MathLib::MakeArray<uint8_t>(0x00);
    std::cout << "Message: {\n" << MathLib::DumpMemory<uint8_t>(message, 16, false, "\t") << "\n}" << std::endl;
    const MathLib::Array<uint8_t> encrypted = rsa.Encrypt(message, publicKey);
    std::cout << "Encrypted: {\n" << MathLib::DumpMemory<uint8_t>(encrypted, 16, false, "\t") << "\n}" << std::endl;
    const MathLib::Array<uint8_t> decrypted = rsa.Decrypt(encrypted, privateKey);
    std::cout << "Decrypted: {\n" << MathLib::DumpMemory<uint8_t>(decrypted, 16, false, "\t") << "\n}" << std::endl;
}