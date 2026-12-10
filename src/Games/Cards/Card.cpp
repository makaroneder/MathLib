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

#include "Card.hpp"

Card::Card(Type type, Color color) : type(type), color(color), selected(false) {}
bool Card::LessThanEqual(const Card& other) const {
    return type <= other.type;
}
MathLib::String Card::ToString(const MathLib::Sequence<char>& padding) const {
    MathLib::String ret = MathLib::CollectionToString(padding);
    switch (type) {
        case Type::C2: {
            ret += "2";
            break;
        }
        case Type::C3: {
            ret += "3";
            break;
        }
        case Type::C4: {
            ret += "4";
            break;
        }
        case Type::C5: {
            ret += "5";
            break;
        }
        case Type::C6: {
            ret += "6";
            break;
        }
        case Type::C7: {
            ret += "7";
            break;
        }
        case Type::C8: {
            ret += "8";
            break;
        }
        case Type::C9: {
            ret += "9";
            break;
        }
        case Type::C10: {
            ret += "10";
            break;
        }
        case Type::Jack: {
            ret += "Jack";
            break;
        }
        case Type::Queen: {
            ret += "Queen";
            break;
        }
        case Type::King: {
            ret += "King";
            break;
        }
        case Type::Ace: {
            ret += "Ace";
            break;
        }
        default: ret += "Unknown";
    }
    ret += " of ";
    switch (color) {
        case Color::Clubs: {
            ret += "clubs";
            break;
        }
        case Color::Diamonds: {
            ret += "diamonds";
            break;
        }
        case Color::Hearts: {
            ret += "hearts";
            break;
        }
        case Color::Spades: {
            ret += "spades";
            break;
        }
        default: ret += "unknown";
    }
    return ret + (selected ? " (selected)" : "");
}