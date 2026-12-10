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
from subprocess import run
from os import path, remove

if __name__ == "__main__":
    if len(argv) < 3:
        print(f"Usage: {argv[0]} <input file> <output file> <flags>")
        exit(1)
    strings : int = 0
    tmpPath : str = argv[1] + ".tmp.asl"
    outputPath : str = path.relpath(argv[2], start = path.dirname(tmpPath))
    with open(tmpPath, "w") as tmpFile:
        with open(argv[1], "r") as inputFile:
            while True:
                chr : str = inputFile.read(1)
                if not chr: break
                if chr == '"':
                    strings += 1
                    if strings == 1:
                        tmpFile.write('"' + outputPath)
                if strings == 0 or strings >= 2: tmpFile.write(chr)
    if run(["iasl"] + argv[3:] + [tmpPath]).returncode:
        print("Failed to compile ASL file")
        exit(1)
    remove(tmpPath)