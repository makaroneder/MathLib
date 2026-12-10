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

#ifdef __x86_64__
#include "RSDP.hpp"
#include <stddef.h>

bool RSDP::IsValid(void) const {
    for (size_t i = 0; expectedSignature[i]; i++)
        if (signature[i] != expectedSignature[i]) return false;
    uint8_t sum = 0;
    const uint8_t* self8 = (const uint8_t*)this;
    for (size_t i = 0; i < sizeof(RSDP); i++) sum += self8[i];
    return !sum;
}
bool RSDP2::IsValid(void) const {
    if (!RSDP::IsValid()) return false;
    uint8_t sum = 0;
    const uint8_t* self8 = (const uint8_t*)this;
    for (size_t i = 0; i < length; i++) sum += self8[i];
    return !sum;
}
RSDP* FindRSDP(void) {
    for (RSDP* rsdp = (RSDP*)0xe0000; (uintptr_t)rsdp < 0xfffff; rsdp = (RSDP*)((uintptr_t)rsdp + 16))
        if (rsdp->IsValid()) return rsdp;
    return nullptr;
}

#endif