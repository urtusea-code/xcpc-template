using u32 = unsigned int;
using u64 = unsigned long long;
using u128 = __uint128_t;

struct barrett {
    u32 p;
    u64 inv_p;

    barrett(u32 _p) : p(_p), inv_p(-1ULL / _p) {}

    u32 reduce(u64 x) const {
        u64 a = u64((u128(x) * inv_p) >> 64);
        u64 b = x - a * p;
        return u32(b >= p ? b - p : b); 
    }
    u32 mul(u32 x, u32 y) const {
        return reduce(u64(x) * y);
    }
    u32 add(u32 x, u32 y) const {
        return (x += y) >= p ? x - p : x;
    }
};