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

#ifndef MathLib_DER_X509_H
#define MathLib_DER_X509_H
#include "DERTerm.hpp"
#include "../Interfaces/Readable.hpp"

namespace MathLib {
    [[nodiscard]] DERTerm CreateX509CertificateTemplate(DERTerm& attributeTypeAndValue, DERTerm& relativeDistinguishedName);
    [[nodiscard]] bool ParseX509Certificate(DERTerm& certificate, Readable& certificateData);
    [[nodiscard]] bool IsX509CertificateValid(const DERTerm& certificate);
    [[nodiscard]] bool IsX509CertificateOwnedBy(const DERTerm& certificate, const MathLib::Sequence<char>& host);
    [[nodiscard]] bool IsX509CertificateSignedBy(const DERTerm& certificate, const DERTerm& signerCertificate);
}

#endif