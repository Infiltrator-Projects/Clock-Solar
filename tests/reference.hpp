// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <numbers>
#include <string>

namespace reference {
inline constexpr char id[] = "solar";
inline constexpr char title[] = "Apparent Solar Clock";
inline constexpr bool needs_longitude = true;
inline constexpr std::int64_t origin = 1704067200000000LL; // 2024-01-01 UTC
inline constexpr double seam = 0.6698938370447249;

// Independent UTC conversion and libm trigonometry on the test host.
// Use the NOAA compact formula directly, including the second harmonic.
inline unsigned observe(std::int64_t us, bool, double longitude)
{
    const auto rem = us % 1000000;
    const auto seconds = us / 1000000 - (rem < 0);
    const std::time_t t = seconds;
    std::tm utc{};
    if (static_cast<std::int64_t>(t) != seconds || !gmtime_r(&t,&utc)) std::abort();
    const int year = utc.tm_year + 1900;
    const bool leap = year%400 == 0 || (year%4 == 0 && year%100 != 0);
    const long double phase = utc.tm_hour*3600 + utc.tm_min*60 + utc.tm_sec
        + (rem < 0 ? rem + 1000000 : rem) / 1e6L;
    const long double g = 2 * std::numbers::pi_v<long double> / (leap ? 366 : 365)
        * (utc.tm_yday + (phase/3600 - 12)/24);
    const auto eq = 229.18L * (0.000075L + 0.001868L*std::cos(g) - 0.032077L*std::sin(g)
                              - 0.014615L*std::cos(2*g) - 0.040849L*std::sin(2*g));
    auto local = std::fmod(phase + longitude * 240.0L + eq * 60,86400.0L);
    if (local < 0) local += 86400;
    return static_cast<unsigned>(std::floor(local));
}

inline std::string display(unsigned sec, bool fine, bool vertical)
{
    char text[48];
    const char sep = vertical ? '\n' : ':', end = vertical ? '\n' : ' ';
    if (fine)
        std::snprintf(text,sizeof text,"%02u%c%02u%c%02u%cSOL",
            sec/3600,sep,sec/60%60,sep,sec%60,end);
    else
        std::snprintf(text,sizeof text,"%02u%c%02u%cSOL",sec/3600,sep,sec/60%60,end);
    return text;
}
} // namespace reference
