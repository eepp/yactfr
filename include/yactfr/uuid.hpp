/*
 * SPDX-FileCopyrightText: 2026 Philippe Proulx <eepp.ca>
 * SPDX-License-Identifier: MIT
 */

#ifndef YACTFR_UUID_HPP
#define YACTFR_UUID_HPP

#include <algorithm>
#include <array>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <iosfwd>
#include <optional>
#include <string>
#include <string_view>

#include "aliases.hpp"

namespace yactfr {

/*!
@brief
    <a href="https://en.wikipedia.org/wiki/Universally_unique_identifier">UUID</a>.

@ingroup common

A UUID object contains the 16&nbsp;bytes of a UUID.

A default-constructed UUID is the nil UUID (all bytes are zero): check
whether or not a UUID is the nil UUID with isNil().

Build a UUID from its canonical textual representation with
fromString(). Get the canonical textual representation of a UUID
with string() or with the <code>operator<<()</code> operator.

Get the bytes of a UUID with data(). Get a single byte by index with
operator[](). Iterate the bytes with begin() and end().

UUIDs are comparable (lexicographic byte order) and hashable
(<code>std::hash<yactfr::Uuid></code>), therefore you may use them as
keys of both ordered and unordered standard containers.
*/
class Uuid final
{
public:
    /// UUID byte.
    using Value = std::uint8_t;

    /// Constant byte iterator.
    using ConstIterator = const Value *;

    /// Standard size type.
    using size_type = std::size_t;

    /// Length of a UUID (bytes; always 16).
    static constexpr size_type length = 16;

    /// Array of UUID bytes.
    using Bytes = std::array<Value, length>;

    /// Standard alias of #Value.
    using value_type = Value;

    /// Standard alias of #ConstIterator.
    using const_iterator = ConstIterator;

    /// Standard alias of #ConstIterator (UUID bytes are read-only).
    using iterator = ConstIterator;

public:
    /*!
    @brief
        Builds the nil UUID (all bytes are zero).
    */
    constexpr Uuid() noexcept = default;

    /*!
    @brief
        Builds a UUID containing a copy of the bytes \p bytes.

    @param[in] bytes
        UUID bytes to copy.
    */
    constexpr explicit Uuid(const Bytes& bytes) noexcept :
        _bytes {bytes}
    {
    }

    /*!
    @brief
        Builds a UUID containing a copy of the 16&nbsp;bytes at
        \p bytes.

    @param[in] bytes
        Pointer to the 16 UUID bytes to copy.

    @pre
        \p bytes is not \c nullptr.
    @pre
        \p bytes points to at least 16&nbsp;available bytes.
    */
    explicit Uuid(const Value * const bytes) noexcept
    {
        assert(bytes);
        std::copy_n(bytes, length, _bytes.begin());
    }

    /// Default copy constructor.
    constexpr Uuid(const Uuid&) noexcept = default;

    /// Default copy assignment operator.
    constexpr Uuid& operator=(const Uuid&) noexcept = default;

    /*!
    @brief
        Builds and returns a UUID from its canonical textual
        representation \p string.

    The canonical textual representation of a UUID is
    32&nbsp;hexadecimal digits (either letter case), in groups of 8,
    4, 4, 4, and 12&nbsp;digits separated with hyphens, for example:

    @code
    40311ef2-16a5-4a16-8ef4-10783d8701ab
    @endcode

    @param[in] string
        Canonical textual representation of the UUID to build.

    @returns
        UUID represented by \p string, or \c std::nullopt if \p string
        isn't a valid canonical textual representation of a UUID.
    */
    static std::optional<Uuid> fromString(std::string_view string) noexcept;

    /*!
    @brief
        Returns whether or not \p string is a valid canonical textual
        representation of a UUID.

    See fromString() to learn the expected format.

    @param[in] string
        String to check.

    @returns
        \c true if \p string is a valid canonical textual
        representation of a UUID.
    */
    static bool isValidString(const std::string_view string) noexcept
    {
        return Uuid::fromString(string).has_value();
    }

    /*!
    @brief
        Canonical textual representation of this UUID, with lowercase
        hexadecimal digits.

    For example:

    @code
    40311ef2-16a5-4a16-8ef4-10783d8701ab
    @endcode
    */
    std::string string() const;

    /// Whether or not this UUID is the nil UUID (all bytes are zero).
    constexpr bool isNil() const noexcept
    {
        for (const auto byte : _bytes) {
            if (byte != 0) {
                return false;
            }
        }

        return true;
    }

    /// Bytes of this UUID.
    constexpr const Bytes& bytes() const noexcept
    {
        return _bytes;
    }

    /// Pointer to the 16 bytes of this UUID.
    constexpr const Value *data() const noexcept
    {
        return _bytes.data();
    }

    /*!
    @brief
        Returns the byte at the index \p index of this UUID.

    @param[in] index
        Index of the byte to return.

    @returns
        Byte at the index \p index.

    @pre
        \p index is less than&nbsp;16.
    */
    Value operator[](const Index index) const noexcept
    {
        assert(index < length);
        return _bytes[index];
    }

    /// Iterator at the first byte of this UUID.
    constexpr ConstIterator begin() const noexcept
    {
        return _bytes.data();
    }

    /// Iterator \em after the last byte of this UUID.
    constexpr ConstIterator end() const noexcept
    {
        return _bytes.data() + length;
    }

    /*!
    @brief
        Equality operator.

    @param[in] other
        Other UUID to compare to.

    @returns
        \c true if \p other has the same bytes as this UUID.
    */
    bool operator==(const Uuid& other) const noexcept
    {
        return _bytes == other._bytes;
    }

    /*!
    @brief
        Non-equality operator.

    @param[in] other
        Other UUID to compare to.

    @returns
        \c true if \p other doesn't have the same bytes as this UUID.
    */
    bool operator!=(const Uuid& other) const noexcept
    {
        return _bytes != other._bytes;
    }

    /*!
    @brief
        Less-than operator.

    The comparison is lexicographic over the 16 bytes, which is the
    same order as comparing the canonical textual representations.

    @param[in] other
        Other UUID to compare to.

    @returns
        \c true if this UUID is less than \p other.
    */
    bool operator<(const Uuid& other) const noexcept
    {
        return _bytes < other._bytes;
    }

    /// Less-than or equal operator (see operator<()).
    bool operator<=(const Uuid& other) const noexcept
    {
        return _bytes <= other._bytes;
    }

    /// Greater-than operator (see operator<()).
    bool operator>(const Uuid& other) const noexcept
    {
        return _bytes > other._bytes;
    }

    /// Greater-than or equal operator (see operator<()).
    bool operator>=(const Uuid& other) const noexcept
    {
        return _bytes >= other._bytes;
    }

private:
    Bytes _bytes = {};
};

/*!
@brief
    Writes the canonical textual representation of \p uuid, with
    lowercase hexadecimal digits, to \p os.

@ingroup common

@param[in] os
    Output stream to write to.
@param[in] uuid
    UUID to write.

@returns
    \p os
*/
std::ostream& operator<<(std::ostream& os, const Uuid& uuid);

} // namespace yactfr

namespace std {

/*!
@brief
    Hash function object for yactfr::Uuid.

@ingroup common
*/
template <>
struct hash<yactfr::Uuid> final
{
    std::size_t operator()(const yactfr::Uuid& uuid) const noexcept
    {
        // FNV-1a over the 16 bytes
        auto hashVal = static_cast<std::uint64_t>(14695981039346656037ULL);

        for (const auto byte : uuid) {
            hashVal ^= byte;
            hashVal *= 1099511628211ULL;
        }

        return static_cast<std::size_t>(hashVal);
    }
};

} // namespace std

#endif // YACTFR_UUID_HPP
