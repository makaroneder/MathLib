/*
Copyright (C) 2026  Mikołaj Staliński <mikistal45@gmail.com>

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

ENTRY(Entry)
SECTIONS {
    . = 2M;
    kernelStart = .;
    .multibootHeader ALIGN(4K) : {
        KEEP(*(.multibootHeader))
    }
    .text ALIGN(4K) : {
        textStart = .;
        KEEP(*(.text))
        KEEP(*(.ctors))
        KEEP(*(.init))
        KEEP(*(.fini))
        *(.text*)
    }
    .data ALIGN(4K) : {
        dataStart = .;
        KEEP(*(.data))
        *(.data*)
    }
    .rodata ALIGN(4K) : {
        rodataStart = .;
        KEEP(*(.rodata))
        *(.rodata*)
    }
    .bss ALIGN(4K) : {
        bssStart = .;
        KEEP(*(COMMON))
        KEEP(*(.bss))
        *(.bss*)
    }
    kernelEnd = .;
}