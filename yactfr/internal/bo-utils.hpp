/*
 * SPDX-FileCopyrightText: 2026 Philippe Proulx <eepp.ca>
 * SPDX-License-Identifier: MIT
 */

/*
 * Byte order utilities.
 *
 * With C++20 and C++23, `nativeBo` and byteSwap() become
 * `std::endian::native` and std::byteswap().
 */

#ifndef YACTFR_INTERNAL_BO_UTILS_HPP
#define YACTFR_INTERNAL_BO_UTILS_HPP

#include <type_traits>

#include <yactfr/metadata/bo.hpp>

namespace yactfr::internal {

static_assert(__BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__ ||
              __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__,
              "Native byte order is either little-endian or big-endian.");

/*
 * Native byte order.
 */
inline constexpr auto nativeBo = __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__ ?
                                 ByteOrder::Big : ByteOrder::Little;

/*
 * Returns `val` with its bytes in reverse order.
 *
 * The built-ins below compile to a single instruction (for example,
 * `bswap` or `movbe` on x86-64) when the target has one.
 */
template <typename ValT>
constexpr ValT byteSwap(const ValT val) noexcept
{
    static_assert(std::is_integral_v<ValT>, "`ValT` is an integral type.");

    using UValT = std::make_unsigned_t<ValT>;

    if constexpr (sizeof val == 1) {
        return val;
    } else if constexpr (sizeof val == 2) {
        return static_cast<ValT>(__builtin_bswap16(static_cast<UValT>(val)));
    } else if constexpr (sizeof val == 4) {
        return static_cast<ValT>(__builtin_bswap32(static_cast<UValT>(val)));
    } else {
        static_assert(sizeof val == 8, "`ValT` has 1, 2, 4, or 8 bytes.");
        return static_cast<ValT>(__builtin_bswap64(static_cast<UValT>(val)));
    }
}

/*
 * Returns `val`, of which the byte order is `BoV`, with the
 * native byte order.
 */
template <ByteOrder BoV, typename ValT>
constexpr ValT toNativeBo(const ValT val) noexcept
{
    if constexpr (BoV == nativeBo) {
        return val;
    } else {
        return byteSwap(val);
    }
}

/*
 * Returns `val`, of which the byte order is `bo`, with the native
 * byte order.
 */
template <typename ValT>
constexpr ValT toNativeBo(const ByteOrder bo, const ValT val) noexcept
{
    return bo == nativeBo ? val : byteSwap(val);
}

} // namespace yactfr::internal

#endif // YACTFR_INTERNAL_BO_UTILS_HPP
