#pragma once

inline long double directed_angle(pair<long long, long long> p, pair<long long, long long> q,
                                  long long center_x = 0, long long center_y = 0) {
    [[maybe_unused]] constexpr long long LIMIT = 1'000'000'000;
    auto valid = [](long long v) { return -LIMIT <= v && v <= LIMIT; };
    assert(valid(center_x) && valid(center_y));
    assert(valid(p.first) && valid(p.second) && valid(q.first) && valid(q.second));
    auto [x, y] = p;
    auto [u, v] = q;
    x -= center_x;
    y -= center_y;
    u -= center_x;
    v -= center_y;
    assert((x || y) && (u || v));
    long long cross = x * v - y * u, dot = x * u + y * v;
    if (!cross) return dot < 0 ? 180.L : 0.L;
    long double deg = atan2l(cross, dot) * (180.L / numbers::pi_v<long double>);
    if (cross > 0) return deg;
    // 微小な時計回りの角度が加算時に 360 度へ丸められる場合を含む。
    return min(360.L + deg, nextafterl(360.L, 0.L));
}
