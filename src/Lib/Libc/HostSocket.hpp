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

#ifndef Freestanding
#ifndef MathLib_Libc_HostSocket_H
#define MathLib_Libc_HostSocket_H
#include "../Interfaces/RWDevice.hpp"

namespace MathLib {
    struct HostSocket : RWDevice {
        HostSocket(bool tcp);
        HostSocket(int handle);
        virtual ~HostSocket(void) override;
        [[nodiscard]] virtual size_t ReadSizedBuffer(void* buffer, size_t size) override;
        [[nodiscard]] virtual size_t WriteSizedBuffer(const void* buffer, size_t size) override;
        [[nodiscard]] virtual bool Skip(size_t size) override;
        [[nodiscard]] bool Bind(size_t port);
        [[nodiscard]] HostSocket* GetConnection(void);
        [[nodiscard]] bool ConnectToIPv4(const MathLib::String& ip, size_t port);
        [[nodiscard]] bool ConnectToHost(const MathLib::String& host, size_t port);
        [[nodiscard]] int GetHandle(void) const;

        private:
        int handle;
    };
}

#endif
#endif