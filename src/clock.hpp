// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include <cstdint>
#include <numbers>

namespace solar {
using Instant = std::int64_t;
inline constexpr Instant day_us = 86'400'000'000;

[[nodiscard]] constexpr bool valid(double longitude) noexcept
{
    return __builtin_isfinite(longitude) && longitude >= -180 && longitude <= 180;
}

struct Date {
    unsigned index; // zero-based day of the Gregorian year
    unsigned days;
    Instant phase;
};

// Day zero of the Gregorian cycle is 1 January of year 1. The first
// three centuries each contain 36,524 days. The last contains an extra
// leap day. No raw timestamp is multiplied or shifted to another epoch.
[[nodiscard]] constexpr Date calendar(Instant us) noexcept
{
    const auto rem = us % day_us;
    const auto days = us / day_us - (rem < 0);
    const auto relative = (days + 719'162) % 146'097;
    const auto position = static_cast<unsigned>(relative < 0 ? relative + 146'097 : relative);
    const unsigned century = position == 146'096 ? 3 : position / 36'524;
    const auto in_century = position - century * 36'524;
    const auto four = in_century / 1461;
    const auto day = in_century % 1461;
    const auto year = day == 1460 ? 3 : day / 365;
    const bool leap = year == 3 && (four != 24 || century == 3);
    return {day - 365 * year, leap ? 366U : 365U, rem < 0 ? rem + day_us : rem};
}

struct Circle { double sine, cosine; };

// Only the annual phase is needed. Reduce to [-pi/4, pi/4], then use
// alternating series of degree 17 and 16. The next terms on that interval
// are below 3e-18 before floating-point rounding. Double-angle identities
// supply the second harmonic without a second range reduction.
[[nodiscard]] constexpr Circle annual(double quarters) noexcept
{
    const int quadrant = static_cast<int>(quarters + 0.5);
    const double x = (quarters - quadrant) * (std::numbers::pi / 2);
    const double z = x * x;
    const double s = x * (1 + z * (-1.0/6 + z * (1.0/120 + z * (-1.0/5040 +
        z * (1.0/362880 + z * (-1.0/39916800 + z * (1.0/6227020800 +
        z * (-1.0/1307674368000 + z / 355687428096000.0))))))));
    const double c = 1 + z * (-1.0/2 + z * (1.0/24 + z * (-1.0/720 +
        z * (1.0/40320 + z * (-1.0/3628800 + z * (1.0/479001600 +
        z * (-1.0/87178291200 + z / 20922789888000.0)))))));
    switch (quadrant) {
        case 1: return {c,-s};
        case 2: return {-s,-c};
        case 3: return {-c,s};
        default: return {s,c};
    }
}

// NOAA/GML compact fractional-year equation of time, expressed in seconds.
[[nodiscard]] constexpr double correction(Date date) noexcept
{
    const auto turns = (date.index + (static_cast<double>(date.phase) / day_us - 0.5)) / date.days;
    const auto [s,c] = annual(4 * turns);
    return (229.18 * 60) * (0.000075 + 0.001868*c - 0.032077*s
                            - 0.014615*(c*c - s*s) - 0.040849*(2*s*c));
}

struct Sample {
    Instant micros;
    unsigned january; // first ms in the new UTC year, or zero outside the search window
    [[nodiscard]] constexpr unsigned second() const noexcept
    {
        return static_cast<unsigned>(micros / 1000000);
    }
};

[[nodiscard, gnu::noinline]] inline Sample sample(Instant us, double longitude) noexcept
{
    const auto date = calendar(us);
    long double value = date.phase + longitude * 240'000'000.0L + correction(date) * 1'000'000.0L;
    // The longitude correction is at most half a day and the seasonal
    // term is under 1,240 seconds. One wrap always suffices.
    if (value < 0) value += day_us;
    if (value >= day_us) value -= day_us;
    const auto until = day_us - date.phase;
    const unsigned january = date.index + 1 == date.days && until <= 61'000'000
        ? static_cast<unsigned>((until + 999) / 1000) : 0;
    return {static_cast<Instant>(value),january};
}

// Compare the numeric bucket that the formatter would display.
[[nodiscard]] inline unsigned bucket(Instant us, double lon, unsigned unit, unsigned ms) noexcept
{
    return sample(us + ms * Instant{1000},lon).second() / unit;
}

// The lower endpoint still has the old label, the upper has the next.
[[nodiscard]] inline unsigned first_change(Instant us, double lon, unsigned unit,
                                           unsigned original, unsigned lo, unsigned hi) noexcept
{
    while (hi-lo > 1) {
        const auto mid = lo + (hi-lo)/2;
        if (bucket(us,lon,unit,mid) == original) lo = mid;
        else hi = mid;
    }
    return hi;
}

// Solve for the first changed whole second or minute. No clock text is
// constructed during scheduling. All probes must be representable instants.
[[nodiscard]] inline bool next_tick(Instant us, double longitude, bool fine,
                                    std::uint32_t &out) noexcept
{
    const unsigned window = fine ? 2000 : 61000;
    const unsigned limit = us > INT64_MAX - window * Instant{1000}
        ? static_cast<unsigned>((INT64_MAX - us) / 1000) : window;
    if (!limit) return false;
    const auto now = sample(us,longitude);
    const unsigned unit = fine ? 1 : 60;
    const auto original = now.second() / unit;

    // The change between 365 and 366 can introduce a small step at
    // January 1. Search each continuous side separately so a transient
    // change, followed by a return to the old reading, cannot be skipped.
    if (now.january && now.january <= limit) {
        const auto edge = now.january;
        if (edge > 1 && bucket(us,longitude,unit,edge-1) != original) out = first_change(us,longitude,unit,original,0,edge-1);
        else if (bucket(us,longitude,unit,edge) != original) out = edge;
        else if (edge < limit && bucket(us,longitude,unit,limit) != original) out = first_change(us,longitude,unit,original,edge,limit);
        else return false;
        return true;
    }

    // The sum of absolute harmonic derivative coefficients gives a rate
    // error below 0.0004 s/s. Over 2 or 61 seconds this contributes at
    // most 0.8 or 24.4 ms. Include the millisecond rounding on both sides.
    const auto delta = static_cast<unsigned>(((original+1)*unit*Instant{1000000} - now.micros) / 1000);
    const unsigned margin = fine ? 2 : 26;
    const auto low = delta > margin ? delta - margin : 0;
    const auto high = delta + margin < limit ? delta + margin : limit;
    if (high <= low || (high == limit && bucket(us,longitude,unit,high) == original)) return false;
    out = first_change(us,longitude,unit,original,low,high);
    return true;
}

static_assert(calendar(0).index == 0 && calendar(0).days == 365);
static_assert(calendar(-1).index == 364 && calendar(-1).phase == day_us - 1);
static_assert(calendar(946684800000000LL).days == 366);
static_assert(calendar(-2208988800000000LL).days == 365);
} // namespace solar
