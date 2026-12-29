// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include "clock.hpp"
#include <cstddef>
#include <span>

namespace solar {
constexpr void pair(char *dest, unsigned n) noexcept
{
    dest[0] = static_cast<char>('0'+n/10);
    dest[1] = static_cast<char>('0'+n%10);
}

[[nodiscard]] constexpr bool format(unsigned sec, bool fine, bool vertical,
                                    std::span<char> out, std::size_t *length) noexcept
{
    const unsigned n = fine ? 12 : 9;
    if (out.size() <= n) return false;
    const char sep = vertical ? '\n' : ':';
    auto *dest = out.data();
    pair(dest,sec/3600);
    dest[2] = sep;
    pair(dest+3,sec/60%60);
    if (fine) {
        dest[5] = sep;
        pair(dest+6,sec%60);
    }
    dest[n-4] = vertical ? '\n' : ' ';
    dest[n-3] = 'S'; dest[n-2] = 'O'; dest[n-1] = 'L';
    dest[n] = '\0';
    if (length) *length = n;
    return true;
}
} // namespace solar
