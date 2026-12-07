/*
 * SPDX-FileCopyrightText: 2026 Philippe Proulx <eepp.ca>
 * SPDX-License-Identifier: MIT
 */

#include <ostream>

#include <yactfr/uuid.hpp>

namespace yactfr {
namespace {

/* Length of the canonical textual representation of a UUID */
constexpr std::size_t uuidStrLen = 36;

/*
 * Returns whether or not the character at the index `index` of the
 * canonical textual representation of a UUID is a hyphen.
 */
constexpr bool isHyphenIndex(const std::size_t index) noexcept
{
    return index == 8 || index == 13 || index == 18 || index == 23;
}

/*
 * Returns the value of the hexadecimal digit `ch`, or -1 if `ch` isn't
 * a hexadecimal digit.
 */
constexpr int hexDigitVal(const char ch) noexcept
{
    if (ch >= '0' && ch <= '9') {
        return ch - '0';
    } else if (ch >= 'a' && ch <= 'f') {
        return ch - 'a' + 10;
    } else if (ch >= 'A' && ch <= 'F') {
        return ch - 'A' + 10;
    }

    return -1;
}

} // namespace

std::optional<Uuid> Uuid::fromString(const std::string_view string) noexcept
{
    if (string.size() != uuidStrLen) {
        return std::nullopt;
    }

    Bytes bytes;
    auto byteIt = bytes.begin();
    auto highNibble = -1;

    for (auto i = 0U; i < uuidStrLen; ++i) {
        if (isHyphenIndex(i)) {
            if (string[i] != '-') {
                return std::nullopt;
            }

            continue;
        }

        const auto nibble = hexDigitVal(string[i]);

        if (nibble < 0) {
            return std::nullopt;
        }

        if (highNibble < 0) {
            highNibble = nibble;
        } else {
            *byteIt = static_cast<Value>((highNibble << 4) | nibble);
            ++byteIt;
            highNibble = -1;
        }
    }

    assert(byteIt == bytes.end());
    return Uuid {bytes};
}

std::string Uuid::string() const
{
    static constexpr auto hexDigits = "0123456789abcdef";
    std::string str;

    str.reserve(uuidStrLen);

    for (auto i = 0U; i < length; ++i) {
        if (i == 4 || i == 6 || i == 8 || i == 10) {
            str += '-';
        }

        str += hexDigits[_bytes[i] >> 4];
        str += hexDigits[_bytes[i] & 0xf];
    }

    return str;
}

std::ostream& operator<<(std::ostream& os, const Uuid& uuid)
{
    return os << uuid.string();
}

} // namespace yactfr
