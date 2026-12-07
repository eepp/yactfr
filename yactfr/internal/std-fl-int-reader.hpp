/*
 * SPDX-FileCopyrightText: 2017-2022 Philippe Proulx <eepp.ca>
 * SPDX-License-Identifier: MIT
 */

/*
 * readStdFlInt() is an ultrafast™ fixed-length integer reading
 * routine for 8-bit-aligned 8-bit, 16-bit, 32-bit, and 64-bit unsigned
 * and signed integers.
 *
 * It uses byteSwap() to swap the byte order, which results in using
 * the `bswap` or `movbe` instruction on x86-64 at least.
 */

#ifndef YACTFR_INTERNAL_STD_FL_INT_READER_HPP
#define YACTFR_INTERNAL_STD_FL_INT_READER_HPP

#include <cstdint>
#include <cstring>
#include <type_traits>

#include <yactfr/metadata/bo.hpp>

#include "bo-utils.hpp"

namespace yactfr::internal {

template <typename ValT>
using GenReadFlIntRetT = std::conditional_t<std::is_signed_v<ValT>, std::int64_t, std::uint64_t>;

/*
 * Reads a fixed-length integer having the native type `ValT` and the
 * byte order `BoV` from `buf`.
 *
 * `BoV` doesn't matter when `ValT` is a single byte.
 */
template <typename ValT, ByteOrder BoV>
auto readStdFlInt(const std::uint8_t * const buf)
{
    ValT val;

    std::memcpy(&val, buf, sizeof val);
    return static_cast<GenReadFlIntRetT<ValT>>(toNativeBo<BoV>(val));
}

} // namespace yactfr::internal

#endif // YACTFR_INTERNAL_STD_FL_INT_READER_HPP
