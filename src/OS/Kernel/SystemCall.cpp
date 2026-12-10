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

#include "SystemCall.hpp"
#include "Arch/Arch.hpp"
#include "VFS.hpp"
#include <Interfaces/Sequence/ExternString.hpp>
#include <ReadWriteSystemCallData.hpp>
#include <OpenSystemCallData.hpp>

uint64_t OnSystemCall(SystemCall systemCall, void* args) {
    switch (systemCall) {
        case SystemCall::Exit: return ArchRemoveTask(*(const uint64_t*)args);
        case SystemCall::GetTask: return ArchGetCurrentTask();
        case SystemCall::AllocateMemory: return (uint64_t)new uint8_t [*(const uint64_t*)args];
        case SystemCall::FreeMemory: {
            delete [] (uint8_t*)args;
            return 0;
        }
        case SystemCall::ReadFile: {
            const ReadWriteSystemCallData* const data = (const ReadWriteSystemCallData*)args;
            return vfs.Read(data->file, (void*)data->address, data->size, data->position);
        }
        case SystemCall::WriteFile: {
            const ReadWriteSystemCallData* const data = (const ReadWriteSystemCallData*)args;
            return vfs.Write(data->file, (const void*)data->address, data->size, data->position);
        }
        case SystemCall::GetSizeOfFile: return vfs.GetSize(*(const uint64_t*)args);
        case SystemCall::CloseFile: return vfs.Close(*(const uint64_t*)args);
        case SystemCall::OpenFile: {
            const OpenSystemCallData* const data = (const OpenSystemCallData*)args;
            return vfs.OpenInternal(MathLib::ExternString((char*)data->path), data->create ? MathLib::OpenMode::Write : MathLib::OpenMode::ReadWrite);
        }
        default: return UINT64_MAX;
    }
}