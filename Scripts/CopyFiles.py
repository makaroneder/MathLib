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
from os import makedirs
from os import path

if __name__ == "__main__":
    if len(argv) < 3:
        print(f"Usage: {argv[0]} <input files> <output directory> <stripped directories>")
        exit(1)
    inputs : set[str] = set(argv[1:-2])
    strip : int = int(argv[-1])
    for input in inputs:
        with open(input, "rb") as inputFile:
            output : str = argv[-2] + '/' + str.join("/", input.split('/')[strip:])
            makedirs(path.dirname(output), exist_ok = True)
            with open(output, "wb") as outputFile:
                outputFile.write(inputFile.read())