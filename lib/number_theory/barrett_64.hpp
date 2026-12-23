using u32 = unsigned int;
using u64 = unsigned long long;
using u128 = __uint128_t;

struct barrett {
    u64 p, lp, hp, d;

    barrett(u64 _p) : p(_p) {
        d = __builtin_clzll(p);
        lp = p << d;
        hp = u64(u128(-1) / lp);
    }

    u64 reduce(u128 x) const {
        u128 a = x << d;
        u64 a0 = u64(a), a1 = u64(a >> 64);
        u128 b = u128(a1) * hp + a;
        u64 b0 = u64(b), b1 = u64(b >> 64) + 1;
        u64 c = a0 - b1 * lp;
        if (c >  b0) c += lp;
        if (c >= lp) c -= lp;
        return c >> d;
    }
    u64 mul(u64 x, u64 y) const {
        return reduce(u128(x) * y);
    }
    u64 add(u64 x, u64 y) const {
        return (x += y) >= p ? x - p : x;
    }
};