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

#include "Curl.hpp"

namespace MathLib {
    Curl::Curl(void) {
        curl = curl_easy_init();
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_USERAGENT, userAgent);
    }
    Curl::~Curl(void) {
        curl_easy_cleanup(curl);
    }
    size_t Curl::WriteCallback(uint8_t* data, size_t count, size_t elementSize, WritableSequence<uint8_t>* output) {
        const size_t size = count * elementSize;
        for (size_t i = 0; i < size; i++)
            if (!output->Add(data[i])) return i;
        return size;
    }
}