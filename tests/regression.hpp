// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
// Compatibility observations from the release preceding this rewrite.
// Keep fixed evidence separate from the independent mathematical model.
#include <limits>
namespace observations {
struct Face {
    Input x;
    const char *language;
    size_t capacity;
    bool ok;
    const char *value;
    size_t length;
};
struct Tick { Input x; bool ok; uint32_t ms; };
inline uint32_t wait(const API *p,Input x) {
    context=x.time;
    uint32_t ms=0;
    REQUIRE(p->next_tick(p,x.time,x.offset,x.fine,x.north,x.east,&ms) && ms);
    return ms;
}
inline void reject(const API *p,Input x) {
    context=x.time;
    std::array<char,512> b{};
    b.fill('@');
    const auto clean=b;
    size_t n=147;
    uint32_t ms=347;
    REQUIRE(!p->format(p,"en",x.time,x.offset,x.fine,x.vertical,x.north,x.east,b.data(),b.size(),&n));
    REQUIRE(!p->next_tick(p,x.time,x.offset,x.fine,x.north,x.east,&ms));
    REQUIRE(n==147 && ms==347 && b==clean);
}
inline S guarded(const API *p,Input x,const char *tag) {
    context=x.time;
    return checked_text([&](char *b,size_t cap,size_t *len){
        return p->format(p,tag,x.time,x.offset,x.fine,x.vertical,x.north,x.east,b,cap,len);
    });
}
// The expected text comes from the independent model. A tick must be
// the first changing millisecond. An unavailable reading can retry at 60 s.
inline void transition(const API *p,Input x) {
    context=x.time;
    S mark=reading(x);
    REQUIRE(mark==show(p,x));
    auto stacked=x;
    stacked.vertical=true;
    expect(p,stacked);
    auto ms=wait(p,x);
    REQUIRE(ms<=86400000);
    if(x.time>INT64_MAX-I(ms)*1000) return;
    Input at=x; at.time+=I(ms)*1000;
    Input last=at;last.time-=1000;
    REQUIRE(show(p,last)==mark);
    if(mark.starts_with("N/A")) {
        REQUIRE(ms<=60000 && (ms==60000 || show(p,at)!=mark));
    } else REQUIRE(show(p,at)!=mark);
}
inline void repeat(const API *p) {
    std::array<Input,24> inputs{};
    std::array<S,24> values;
    std::array<uint32_t,24> timers{};
    for(int k=0;k<24;++k) {
        inputs[k]={k*7404013327LL-day,39600,-36.4,145.35,bool(k%2),bool(k&2)};
        values[k]=reading(inputs[k]);
        timers[k]=wait(p,inputs[k]);
    }
    concurrent([&](size_t i) {
        const auto k=i%inputs.size();
        REQUIRE(show(p,inputs[k])==values[k] && wait(p,inputs[k])==timers[k]);
    });
}
} // namespace observations
void regression(const API *p,bool extended) {
    using namespace observations;
    constexpr Time hour=3600*second;
    constexpr Time epoch=1704067200000000LL;
    (void)hour; (void)epoch;
    static constexpr Face faces[] = {
        {{INT64_MIN, -43200, -36.4, 145.4, false, false}, nullptr, 512, true, "05:42 SOL", 9},
        {{INT64_MIN, 0, -36.4, 145.4, false, false}, nullptr, 512, true, "05:42 SOL", 9},
        {{INT64_MIN, 39600, -36.4, 145.4, false, false}, nullptr, 512, true, "05:42 SOL", 9},
        {{INT64_MIN, -43200, -36.4, 145.4, false, true}, nullptr, 512, true, "05\n42\nSOL", 9},
        {{INT64_MIN, 0, -36.4, 145.4, false, true}, nullptr, 512, true, "05\n42\nSOL", 9},
        {{INT64_MIN, 39600, -36.4, 145.4, false, true}, nullptr, 512, true, "05\n42\nSOL", 9},
        {{INT64_MIN, -43200, -36.4, 145.4, true, false}, nullptr, 512, true, "05:42:41 SOL", 12},
        {{INT64_MIN, 0, -36.4, 145.4, true, false}, nullptr, 512, true, "05:42:41 SOL", 12},
        {{INT64_MIN, 39600, -36.4, 145.4, true, false}, nullptr, 512, true, "05:42:41 SOL", 12},
        {{INT64_MIN, -43200, -36.4, 145.4, true, true}, nullptr, 512, true, "05\n42\n41\nSOL", 12},
        {{INT64_MIN, 0, -36.4, 145.4, true, true}, nullptr, 512, true, "05\n42\n41\nSOL", 12},
        {{INT64_MIN, 39600, -36.4, 145.4, true, true}, nullptr, 512, true, "05\n42\n41\nSOL", 12},
        {{INT64_MAX, -43200, -36.4, 145.4, false, false}, nullptr, 512, true, "13:35 SOL", 9},
        {{INT64_MAX, 0, -36.4, 145.4, false, false}, nullptr, 512, true, "13:35 SOL", 9},
        {{INT64_MAX, 39600, -36.4, 145.4, false, false}, nullptr, 512, true, "13:35 SOL", 9},
        {{INT64_MAX, -43200, -36.4, 145.4, false, true}, nullptr, 512, true, "13\n35\nSOL", 9},
        {{INT64_MAX, 0, -36.4, 145.4, false, true}, nullptr, 512, true, "13\n35\nSOL", 9},
        {{INT64_MAX, 39600, -36.4, 145.4, false, true}, nullptr, 512, true, "13\n35\nSOL", 9},
        {{INT64_MAX, -43200, -36.4, 145.4, true, false}, nullptr, 512, true, "13:35:54 SOL", 12},
        {{INT64_MAX, 0, -36.4, 145.4, true, false}, nullptr, 512, true, "13:35:54 SOL", 12},
        {{INT64_MAX, 39600, -36.4, 145.4, true, false}, nullptr, 512, true, "13:35:54 SOL", 12},
        {{INT64_MAX, -43200, -36.4, 145.4, true, true}, nullptr, 512, true, "13\n35\n54\nSOL", 12},
        {{INT64_MAX, 0, -36.4, 145.4, true, true}, nullptr, 512, true, "13\n35\n54\nSOL", 12},
        {{INT64_MAX, 39600, -36.4, 145.4, true, true}, nullptr, 512, true, "13\n35\n54\nSOL", 12},
        {{-1, -43200, -36.4, 145.4, false, false}, nullptr, 512, true, "09:38 SOL", 9},
        {{-1, 0, -36.4, 145.4, false, false}, nullptr, 512, true, "09:38 SOL", 9},
        {{-1, 39600, -36.4, 145.4, false, false}, nullptr, 512, true, "09:38 SOL", 9},
        {{-1, -43200, -36.4, 145.4, false, true}, nullptr, 512, true, "09\n38\nSOL", 9},
        {{-1, 0, -36.4, 145.4, false, true}, nullptr, 512, true, "09\n38\nSOL", 9},
        {{-1, 39600, -36.4, 145.4, false, true}, nullptr, 512, true, "09\n38\nSOL", 9},
        {{-1, -43200, -36.4, 145.4, true, false}, nullptr, 512, true, "09:38:55 SOL", 12},
        {{-1, 0, -36.4, 145.4, true, false}, nullptr, 512, true, "09:38:55 SOL", 12},
        {{-1, 39600, -36.4, 145.4, true, false}, nullptr, 512, true, "09:38:55 SOL", 12},
        {{-1, -43200, -36.4, 145.4, true, true}, nullptr, 512, true, "09\n38\n55\nSOL", 12},
        {{-1, 0, -36.4, 145.4, true, true}, nullptr, 512, true, "09\n38\n55\nSOL", 12},
        {{-1, 39600, -36.4, 145.4, true, true}, nullptr, 512, true, "09\n38\n55\nSOL", 12},
        {{0, -43200, -36.4, 145.4, false, false}, nullptr, 512, true, "09:38 SOL", 9},
        {{0, 0, -36.4, 145.4, false, false}, nullptr, 512, true, "09:38 SOL", 9},
        {{0, 39600, -36.4, 145.4, false, false}, nullptr, 512, true, "09:38 SOL", 9},
        {{0, -43200, -36.4, 145.4, false, true}, nullptr, 512, true, "09\n38\nSOL", 9},
        {{0, 0, -36.4, 145.4, false, true}, nullptr, 512, true, "09\n38\nSOL", 9},
        {{0, 39600, -36.4, 145.4, false, true}, nullptr, 512, true, "09\n38\nSOL", 9},
        {{0, -43200, -36.4, 145.4, true, false}, nullptr, 512, true, "09:38:55 SOL", 12},
        {{0, 0, -36.4, 145.4, true, false}, nullptr, 512, true, "09:38:55 SOL", 12},
        {{0, 39600, -36.4, 145.4, true, false}, nullptr, 512, true, "09:38:55 SOL", 12},
        {{0, -43200, -36.4, 145.4, true, true}, nullptr, 512, true, "09\n38\n55\nSOL", 12},
        {{0, 0, -36.4, 145.4, true, true}, nullptr, 512, true, "09\n38\n55\nSOL", 12},
        {{0, 39600, -36.4, 145.4, true, true}, nullptr, 512, true, "09\n38\n55\nSOL", 12},
        {{946728000000000LL, -43200, -36.4, 145.4, false, false}, nullptr, 512, true, "21:38 SOL", 9},
        {{946728000000000LL, 0, -36.4, 145.4, false, false}, nullptr, 512, true, "21:38 SOL", 9},
        {{946728000000000LL, 39600, -36.4, 145.4, false, false}, nullptr, 512, true, "21:38 SOL", 9},
        {{946728000000000LL, -43200, -36.4, 145.4, false, true}, nullptr, 512, true, "21\n38\nSOL", 9},
        {{946728000000000LL, 0, -36.4, 145.4, false, true}, nullptr, 512, true, "21\n38\nSOL", 9},
        {{946728000000000LL, 39600, -36.4, 145.4, false, true}, nullptr, 512, true, "21\n38\nSOL", 9},
        {{946728000000000LL, -43200, -36.4, 145.4, true, false}, nullptr, 512, true, "21:38:41 SOL", 12},
        {{946728000000000LL, 0, -36.4, 145.4, true, false}, nullptr, 512, true, "21:38:41 SOL", 12},
        {{946728000000000LL, 39600, -36.4, 145.4, true, false}, nullptr, 512, true, "21:38:41 SOL", 12},
        {{946728000000000LL, -43200, -36.4, 145.4, true, true}, nullptr, 512, true, "21\n38\n41\nSOL", 12},
        {{946728000000000LL, 0, -36.4, 145.4, true, true}, nullptr, 512, true, "21\n38\n41\nSOL", 12},
        {{946728000000000LL, 39600, -36.4, 145.4, true, true}, nullptr, 512, true, "21\n38\n41\nSOL", 12},
        {{1793102400000000LL, -43200, -36.4, 145.4, false, false}, nullptr, 512, true, "21:57 SOL", 9},
        {{1793102400000000LL, 0, -36.4, 145.4, false, false}, nullptr, 512, true, "21:57 SOL", 9},
        {{1793102400000000LL, 39600, -36.4, 145.4, false, false}, nullptr, 512, true, "21:57 SOL", 9},
        {{1793102400000000LL, -43200, -36.4, 145.4, false, true}, nullptr, 512, true, "21\n57\nSOL", 9},
        {{1793102400000000LL, 0, -36.4, 145.4, false, true}, nullptr, 512, true, "21\n57\nSOL", 9},
        {{1793102400000000LL, 39600, -36.4, 145.4, false, true}, nullptr, 512, true, "21\n57\nSOL", 9},
        {{1793102400000000LL, -43200, -36.4, 145.4, true, false}, nullptr, 512, true, "21:57:46 SOL", 12},
        {{1793102400000000LL, 0, -36.4, 145.4, true, false}, nullptr, 512, true, "21:57:46 SOL", 12},
        {{1793102400000000LL, 39600, -36.4, 145.4, true, false}, nullptr, 512, true, "21:57:46 SOL", 12},
        {{1793102400000000LL, -43200, -36.4, 145.4, true, true}, nullptr, 512, true, "21\n57\n46\nSOL", 12},
        {{1793102400000000LL, 0, -36.4, 145.4, true, true}, nullptr, 512, true, "21\n57\n46\nSOL", 12},
        {{1793102400000000LL, 39600, -36.4, 145.4, true, true}, nullptr, 512, true, "21\n57\n46\nSOL", 12},
        {{-2208943503210877LL, INT32_MIN, 35, 135, false, false}, nullptr, 512, true, "21:32 SOL", 9},
        {{-2208943503210877LL, INT32_MIN, 35, 135, false, true}, nullptr, 512, true, "21\n32\nSOL", 9},
        {{-2208943503210877LL, INT32_MIN, 35, 135, true, false}, nullptr, 512, true, "21:32:01 SOL", 12},
        {{-2208943503210877LL, INT32_MIN, 35, 135, true, true}, nullptr, 512, true, "21\n32\n01\nSOL", 12},
        {{-2179154203483188LL, 3600, 51.5, -0.1, false, false}, nullptr, 512, true, "07:29 SOL", 9},
        {{-2179154203483188LL, 3600, 51.5, -0.1, false, true}, nullptr, 512, true, "07\n29\nSOL", 9},
        {{-2179154203483188LL, 3600, 51.5, -0.1, true, false}, nullptr, 512, true, "07:29:13 SOL", 12},
        {{-2179154203483188LL, 3600, 51.5, -0.1, true, true}, nullptr, 512, true, "07\n29\n13\nSOL", 12},
        {{-1404601749546339LL, 19800, 90, 180, false, false}, nullptr, 512, true, "12:47 SOL", 9},
        {{-1404601749546339LL, 19800, 90, 180, false, true}, nullptr, 512, true, "12\n47\nSOL", 9},
        {{-1404601749546339LL, 19800, 90, 180, true, false}, nullptr, 512, true, "12:47:53 SOL", 12},
        {{-1404601749546339LL, 19800, 90, 180, true, true}, nullptr, 512, true, "12\n47\n53\nSOL", 12},
        {{-761759134940378LL, 19800, -37.8, 144.9, false, false}, nullptr, 512, true, "18:09 SOL", 9},
        {{-761759134940378LL, 19800, -37.8, 144.9, false, true}, nullptr, 512, true, "18\n09\nSOL", 9},
        {{-761759134940378LL, 19800, -37.8, 144.9, true, false}, nullptr, 512, true, "18:09:48 SOL", 12},
        {{-761759134940378LL, 19800, -37.8, 144.9, true, true}, nullptr, 512, true, "18\n09\n48\nSOL", 12},
        {{13348279834277LL, 50400, 65, 20, false, false}, nullptr, 512, true, "13:13 SOL", 9},
        {{13348279834277LL, 50400, 65, 20, false, true}, nullptr, 512, true, "13\n13\nSOL", 9},
        {{13348279834277LL, 50400, 65, 20, true, false}, nullptr, 512, true, "13:13:25 SOL", 12},
        {{13348279834277LL, 50400, 65, 20, true, true}, nullptr, 512, true, "13\n13\n25\nSOL", 12},
        {{806048594475515LL, 50400, -90, -180, false, false}, nullptr, 512, true, "18:17 SOL", 9},
        {{806048594475515LL, 50400, -90, -180, false, true}, nullptr, 512, true, "18\n17\nSOL", 9},
        {{806048594475515LL, 50400, -90, -180, true, false}, nullptr, 512, true, "18:17:09 SOL", 12},
        {{806048594475515LL, 50400, -90, -180, true, true}, nullptr, 512, true, "18\n17\n09\nSOL", 12},
        {{938781296789123LL, INT32_MAX, 0, 0, false, false}, nullptr, 512, true, "12:45 SOL", 9},
        {{938781296789123LL, INT32_MAX, 0, 0, false, true}, nullptr, 512, true, "12\n45\nSOL", 9},
        {{938781296789123LL, INT32_MAX, 0, 0, true, false}, nullptr, 512, true, "12:45:25 SOL", 12},
        {{938781296789123LL, INT32_MAX, 0, 0, true, true}, nullptr, 512, true, "12\n45\n25\nSOL", 12},
        {{967811696789123LL, 0, -65, -20, false, false}, nullptr, 512, true, "11:14 SOL", 9},
        {{967811696789123LL, 0, -65, -20, false, true}, nullptr, 512, true, "11\n14\nSOL", 9},
        {{967811696789123LL, 0, -65, -20, true, false}, nullptr, 512, true, "11:14:41 SOL", 12},
        {{967811696789123LL, 0, -65, -20, true, true}, nullptr, 512, true, "11\n14\n41\nSOL", 12},
        {{999002096789123LL, INT32_MIN, 35, 135, false, false}, nullptr, 512, true, "21:33 SOL", 9},
        {{999002096789123LL, INT32_MIN, 35, 135, false, true}, nullptr, 512, true, "21\n33\nSOL", 9},
        {{999002096789123LL, INT32_MIN, 35, 135, true, false}, nullptr, 512, true, "21:33:18 SOL", 12},
        {{999002096789123LL, INT32_MIN, 35, 135, true, true}, nullptr, 512, true, "21\n33\n18\nSOL", 12},
        {{1264355547871228LL, 19800, 51.5, -0.1, false, false}, nullptr, 512, true, "17:40 SOL", 9},
        {{1264355547871228LL, 19800, 51.5, -0.1, false, true}, nullptr, 512, true, "17\n40\nSOL", 9},
        {{1264355547871228LL, 19800, 51.5, -0.1, true, false}, nullptr, 512, true, "17:40:33 SOL", 12},
        {{1264355547871228LL, 19800, 51.5, -0.1, true, true}, nullptr, 512, true, "17\n40\n33\nSOL", 12},
        {{1711974896789123LL, INT32_MAX, 90, 180, false, false}, nullptr, 512, true, "00:30 SOL", 9},
        {{1711974896789123LL, INT32_MAX, 90, 180, false, true}, nullptr, 512, true, "00\n30\nSOL", 9},
        {{1711974896789123LL, INT32_MAX, 90, 180, true, false}, nullptr, 512, true, "00:30:48 SOL", 12},
        {{1711974896789123LL, INT32_MAX, 90, 180, true, true}, nullptr, 512, true, "00\n30\n48\nSOL", 12},
        {{1743165296789123LL, INT32_MIN, -37.8, 144.9, false, false}, nullptr, 512, true, "22:08 SOL", 9},
        {{1743165296789123LL, INT32_MIN, -37.8, 144.9, false, true}, nullptr, 512, true, "22\n08\nSOL", 9},
        {{1743165296789123LL, INT32_MIN, -37.8, 144.9, true, false}, nullptr, 512, true, "22:08:54 SOL", 12},
        {{1743165296789123LL, INT32_MIN, -37.8, 144.9, true, true}, nullptr, 512, true, "22\n08\n54\nSOL", 12},
        {{1772282096789123LL, INT32_MIN, 65, 20, false, false}, nullptr, 512, true, "13:41 SOL", 9},
        {{1772282096789123LL, INT32_MIN, 65, 20, false, true}, nullptr, 512, true, "13\n41\nSOL", 9},
        {{1772282096789123LL, INT32_MIN, 65, 20, true, false}, nullptr, 512, true, "13:41:52 SOL", 12},
        {{1772282096789123LL, INT32_MIN, 65, 20, true, true}, nullptr, 512, true, "13\n41\n52\nSOL", 12},
        {{1833021296789123LL, 0, -90, -180, false, false}, nullptr, 512, true, "00:21 SOL", 9},
        {{1833021296789123LL, 0, -90, -180, false, true}, nullptr, 512, true, "00\n21\nSOL", 9},
        {{1833021296789123LL, 0, -90, -180, true, false}, nullptr, 512, true, "00:21:47 SOL", 12},
        {{1833021296789123LL, 0, -90, -180, true, true}, nullptr, 512, true, "00\n21\n47\nSOL", 12},
        {{1880832105153851LL, -43200, 0, 0, false, false}, nullptr, 512, true, "21:15 SOL", 9},
        {{1880832105153851LL, -43200, 0, 0, false, true}, nullptr, 512, true, "21\n15\nSOL", 9},
        {{1880832105153851LL, -43200, 0, 0, true, false}, nullptr, 512, true, "21:15:44 SOL", 12},
        {{1880832105153851LL, -43200, 0, 0, true, true}, nullptr, 512, true, "21\n15\n44\nSOL", 12},
        {{2532083696789123LL, 50400, -65, -20, false, false}, nullptr, 512, true, "11:09 SOL", 9},
        {{2532083696789123LL, 50400, -65, -20, false, true}, nullptr, 512, true, "11\n09\nSOL", 9},
        {{2532083696789123LL, 50400, -65, -20, true, false}, nullptr, 512, true, "11:09:18 SOL", 12},
        {{2532083696789123LL, 50400, -65, -20, true, true}, nullptr, 512, true, "11\n09\n18\nSOL", 12},
        {{2671611918726149LL, 3600, 35, 135, false, false}, nullptr, 512, true, "19:23 SOL", 9},
        {{2671611918726149LL, 3600, 35, 135, false, true}, nullptr, 512, true, "19\n23\nSOL", 9},
        {{2671611918726149LL, 3600, 35, 135, true, false}, nullptr, 512, true, "19:23:57 SOL", 12},
        {{2671611918726149LL, 3600, 35, 135, true, true}, nullptr, 512, true, "19\n23\n57\nSOL", 12},
        {{3401592725921722LL, 3600, 51.5, -0.1, false, false}, nullptr, 512, true, "07:06 SOL", 9},
        {{3401592725921722LL, 3600, 51.5, -0.1, false, true}, nullptr, 512, true, "07\n06\nSOL", 9},
        {{3401592725921722LL, 3600, 51.5, -0.1, true, false}, nullptr, 512, true, "07:06:16 SOL", 12},
        {{3401592725921722LL, 3600, 51.5, -0.1, true, true}, nullptr, 512, true, "07\n06\n16\nSOL", 12},
        {{4074714011293492LL, 0, 90, 180, false, false}, nullptr, 512, true, "12:45 SOL", 9},
        {{4074714011293492LL, 0, 90, 180, false, true}, nullptr, 512, true, "12\n45\nSOL", 9},
        {{4074714011293492LL, 0, 90, 180, true, false}, nullptr, 512, true, "12:45:55 SOL", 12},
        {{4074714011293492LL, 0, 90, 180, true, true}, nullptr, 512, true, "12\n45\n55\nSOL", 12},
        {{4104822896789123LL, -43200, -37.8, 144.9, false, false}, nullptr, 512, true, "22:02 SOL", 9},
        {{4104822896789123LL, -43200, -37.8, 144.9, false, true}, nullptr, 512, true, "22\n02\nSOL", 9},
        {{4104822896789123LL, -43200, -37.8, 144.9, true, false}, nullptr, 512, true, "22:02:08 SOL", 12},
        {{4104822896789123LL, -43200, -37.8, 144.9, true, true}, nullptr, 512, true, "22\n02\n08\nSOL", 12},
    };
    static constexpr Tick ticks[] = {
        {{INT64_MIN, 39600, -36.4, 145.4, false, false}, true, 18650},
        {{INT64_MIN, 39600, -36.4, 145.4, true, false}, true, 644},
        {{INT64_MAX, 39600, -36.4, 145.4, false, false}, false, 123456789},
        {{INT64_MAX, 39600, -36.4, 145.4, true, false}, false, 123456789},
        {{-1, 39600, -36.4, 145.4, false, false}, true, 4758},
        {{-1, 39600, -36.4, 145.4, true, false}, true, 757},
        {{0, 39600, -36.4, 145.4, false, false}, true, 4758},
        {{0, 39600, -36.4, 145.4, true, false}, true, 757},
        {{946728000000000LL, 39600, -36.4, 145.4, false, false}, true, 18256},
        {{946728000000000LL, 39600, -36.4, 145.4, true, false}, true, 251},
        {{1793102400000000LL, 39600, -36.4, 145.4, false, false}, true, 13307},
        {{1793102400000000LL, 39600, -36.4, 145.4, true, false}, true, 307},
    };
    for (const auto &r : faces) {
        auto x=r.x;
        context=x.time;
        std::array<char,514> b;
        b.fill('!');
        const auto clean=b;
        size_t n=123456789;
        REQUIRE(r.capacity<=512);
        bool ok=p->format(p,r.language,x.time,x.offset,x.fine,x.vertical,x.north,x.east,
                          b.data()+1,r.capacity,&n);
        REQUIRE(ok==r.ok && n==r.length);
        if(ok) {
            REQUIRE(n<r.capacity && n==std::strlen(r.value));
            REQUIRE(std::memcmp(b.data()+1,r.value,n+1)==0);
            REQUIRE(b.front()=='!' && b[n+2]=='!');
        } else REQUIRE(b==clean);
    }
    for (const auto &r : ticks) {
        auto x=r.x;
        context=x.time;
        uint32_t delay=123456789;
        REQUIRE(p->next_tick(p,x.time,x.offset,x.fine,x.north,x.east,&delay)==r.ok);
        REQUIRE(delay==r.ms);
    }
    const char *tags[]={nullptr,"","en_AU","ja_JP","zh_TW","zh-Hant-HK","ko_KR","ar_EG",
                        "ru_RU","it_IT","fr_FR","pt_BR","de_DE","es_ES","ZH-TW","jaunty"};
    for(auto tag:tags) for(bool fine:{false,true}) for(bool v:{false,true}) {
        Input x{1798540215111222LL,19800,-36.4,145.35,fine,v};
        REQUIRE(guarded(p,x,tag)==show(p,x,tag));
        REQUIRE(wait(p,x)>0);
    }
    for(double x : {std::numeric_limits<double>::infinity(),std::nan("")}) {
        reject(p,{0,0,x,0,false,false});
        reject(p,{0,0,0,x,true,false});
    }
    for (bool fine:{false,true}) for(bool v:{false,true}) {
        for (Input x : {Input{0,0,0,0,fine,v},Input{epoch,0,90,0,fine,v},Input{-1,0,-36.4,145.4,fine,v}})
            REQUIRE(guarded(p,x,"en")==reading(x));
    }
    std::printf("Matched %zu fixed cases and storage boundaries\n",std::size(faces)+std::size(ticks));
    repeat(p);
    constexpr I origin=epoch;
    auto both=[&](Time u,int zone,double lon) {
        for(bool fine:{false,true}) {
            Input x{u,zone,0,lon,fine,false};
            expect(p,x);x.vertical=true;expect(p,x);
            uint32_t ms=123456789;
            if(p->next_tick(p,u,zone,fine,0,lon,&ms)) {
                REQUIRE(ms>0 && u<=INT64_MAX-1000*I(ms));
                transition(p,{u,zone,0,lon,fine,false});
            } else REQUIRE(ms==123456789 && u>INT64_MAX-1000);
        }
    };
    const I moments[]={INT64_MIN,INT64_MIN+1,-day-1,-day,-day+1,-1000001,-1000,-1,0,1,
        999,1000,1001,day-1,day,day+1,946728000000000LL,origin-1,origin,origin+1,INT64_MAX-1,INT64_MAX};
    for(int offset : {INT32_MIN,-43200,-37,0,1,19800,39600,50400,INT32_MAX})
        for(auto t:moments) both(t,offset,145.4);
    for(I s=0;s<86400;++s) both(epoch+s*second+(s*104729)%second,39600,145.4);
    for (bool fine:{false,true}) for(bool v:{false,true})
        for(auto x:{Input{INT64_MIN,0,0,-180,fine,v},Input{INT64_MAX,0,0,180,fine,v}})
            REQUIRE(guarded(p,x,"en")==reading(x));
    // Validate the terminal representable interval and the short change
    // around a leap-year boundary by visiting every millisecond in order.
    auto scan=[&](I base_us,bool fine,double lon,int window,bool terminal) {
        auto phase=[&](I u) {
            auto f=apparent({u,0,0,lon,fine,false},lon);
            return mod(Time(std::floor(f)),86400)/(fine?1:60);
        };
        int first=0;
        for(int i=1;i<=window;++i) if(phase(base_us+i*1000)!=phase(base_us)){
            first=i;
            break;
        }
        REQUIRE(terminal || first);
        uint32_t ms=713;
        context=base_us;
        REQUIRE(p->next_tick(p,base_us,0,fine,0,lon,&ms)==bool(first));
        REQUIRE(ms==(first?unsigned(first):713));
    };
    if(extended) {
        for(I j=0;j<146097;++j) {
            double lon=j%72==0?-180.:j%72==1?180.:((j*7817)%3600001-1800000)/10000.;
            both(epoch+j*day+(j*123456789)%day,-12600,lon);
        }
        for(bool fine:{false,true}) {
            for(I t : std::array<I,2>{origin,1735689600000000LL})
                for(int ms=200;ms;--ms) scan(t-ms*1000,fine,0.6698938370447249,61000,false);
            for(int ms:{1,1000,2000,30000,60000}) scan(INT64_MAX-1000*ms,fine,0,ms,true);
        }
    }

}
