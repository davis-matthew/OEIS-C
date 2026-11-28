/*
 * A327009  Indices of records in A327007.
 * https://oeis.org/A327009
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A327010(n-1)^2 - 1 for n >= 6; for n <= 5, a(n) =
 *            smallest m with A327007(m) = n-1 (direct search)
 * Range:     u8 n <= 7, u16 n <= 12, u32 n <= 21, u64 n <= 26, u128 n <= 26,
 *            big any n
 * Validated: partial, pass, 26 terms through n = 26 (2026-11-21)
 * Helpers:   isqrt
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/isqrt.h"

static seq_t A327007_a(idx_t n)
{
    idx_t s = isqrt(n);
    seq_t target = (seq_t)s;
    seq_t x = (seq_t)n;
    seq_t cnt = 0;
    while (x != target)
    {
        idx_t nx = n / (idx_t)x;
        seq_t ndiv = (seq_t)nx;
        x = (x + ndiv) / 2;
        ++cnt;
    }
    return cnt;
}

static uint64_t A327010_f64(uint64_t m)
{
    uint64_t nsq = m * m;
    uint64_t x = nsq;
    uint64_t steps = 0;
    while (x > m) {
        uint64_t two_x = x << 1;
        uint64_t nx = x / 2 + nsq / two_x;
        if ((x & 1) && (nsq % two_x >= x))
            ++nx;
        x = nx;
        ++steps;
    }
    return steps;
}

static uint64_t A327010_f128(uint64_t m)
{
    unsigned __int128 nsq = (unsigned __int128)m * m;
    unsigned __int128 x = nsq;
    uint64_t steps = 0;
    while (x > (unsigned __int128)m) {
        unsigned __int128 two_x = x << 1;
        unsigned __int128 nx = x / 2 + nsq / two_x;
        if ((x & 1) && (nsq % two_x >= x))
            ++nx;
        x = nx;
        ++steps;
    }
    return steps;
}

static uint64_t A327010_f(uint64_t m)
{
    if (m <= 3000000000ULL)
        return A327010_f64(m);
    return A327010_f128(m);
}

static uint64_t A327010_isqrt(uint64_t v)
{
    uint64_t r = 0, bit = (uint64_t)1 << 62;
    while (bit > v) bit >>= 2;
    while (bit) {
        if (v >= r + bit) { v -= r + bit; r = (r >> 1) + bit; }
        else r >>= 1;
        bit >>= 2;
    }
    return r;
}

static uint64_t A327010_a(uint64_t n)
{
    uint64_t k = n - 1;
    uint64_t hi = 1;
    while (A327010_f(hi) < k && hi < ((uint64_t)1 << 40))
        hi *= 2;
    uint64_t lo = 1;
    while (lo < hi) {
        uint64_t mid = lo + (hi - lo) / 2;
        if (A327010_f(mid) >= k)
            hi = mid;
        else
            lo = mid + 1;
    }
    uint64_t w = 8 * A327010_isqrt(lo) + 64;
    uint64_t start = (lo > w) ? lo - w : 1;
    uint64_t end = lo + w;
    for (uint64_t m = start; m <= end; m++) {
        if (A327010_f(m) == k)
            return m;
    }
    for (uint64_t m = end + 1;; m++) {
        if (A327010_f(m) == k)
            return m;
    }
}

seq_t a(idx_t n)
{
    if (n < 6) {
        idx_t m = 1;
        seq_t target = (seq_t)(n - 1);
        while (A327007_a(m) != target)
            ++m;
        return (seq_t)m;
    }
    uint64_t r = A327010_a((uint64_t)n - 1);
    return (seq_t)r * (seq_t)r - 1;
}
