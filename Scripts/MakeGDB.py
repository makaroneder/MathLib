# Copyright (C) 2026  Mikołaj Staliński <mikistal45@gmail.com>
#
# This program is free software: you can redistribute it and/or modify
# it under the terms of the GNU General Public License as published by
# the Free Software Foundation, either version 3 of the License, or
# (at your option) any later version.
#
# This program is distributed in the hope that it will be useful,
# but WITHOUT ANY WARRANTY; without even the implied warranty of
# MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
# GNU General Public License for more details.
#
# You should have received a copy of the GNU General Public License
# along with this program.  If not, see <https://www.gnu.org/licenses/>.

from sys import argv, exit

if __name__ == "__main__":
    if len(argv) < 5:
        print(f"Usage: {argv[0]} <output file> <symbol file> <breakpoint> <commands>")
        exit(1)
    with open(argv[1], "w") as file:
        file.write("set disassembly-flavor intel\n")
        file.write(f"symbol-file {argv[2]}\n")
        file.write(f"break *{argv[3]}\n")
        file.write(f"target remote | {" ".join(argv[4:])} -S -gdb stdio\n")
        file.write("continue\n")