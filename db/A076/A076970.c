/*
 * A076970  a(n) = A076969(n)^(1/3).
 * https://oeis.org/A076970
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A076969(n)^(1/3), where A076969(1) = 1 and A076969(n+1) =
 *            smallest cube greater than the n-th partial sum. The code finds
 *            each cube root k = floor(cbrt(S)) + 1 directly, using a 128-bit
 *            partial sum S
 * Range:     u8 n <= 21, u16 n <= 45, u32 n <= 48, u64 n <= 48, u128 n <= 48,
 *            big any n
 * Validated: partial, pass, 48 terms through n = 48 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>

typedef unsigned __int128 u128_t;

static uint64_t A076970_fcr128(u128_t s)
{
    uint64_t lo = 0, hi = (uint64_t)1 << 42;
    while (lo < hi) {
        uint64_t mid = lo + (hi - lo + 1) / 2;
        u128_t m3 = (u128_t)mid * mid * mid;
        if (m3 <= s) lo = mid; else hi = mid - 1;
    }
    return lo;
}

static seq_t A076970_fcr_seq(seq_t x)
{
    seq_t lo = 0, hi = 1;
    while (hi * hi * hi <= x) hi <<= 1;
    while (lo < hi) {
        seq_t mid = (lo + hi) >> 1;
        if (mid * mid * mid <= x) lo = mid + 1; else hi = mid;
    }
    return lo - 1;
}

seq_t a(idx_t n)
{
    u128_t S = 0;
    idx_t i = 1;
    const uint64_t LIM = (uint64_t)1 << 40;
    for (; i <= n; ++i) {
        uint64_t k = A076970_fcr128(S) + 1;
        if (k >= LIM) break;
        if (i == n) return (seq_t)k;
        S += (u128_t)k * k * k;
    }
    /* Tier 2: continue in seq_t (large k, wide builds only) */
    seq_t T = ((seq_t)(uint64_t)(S >> 64) << 64) + (seq_t)(uint64_t)S;
    for (; ; ++i) {
        seq_t k = A076970_fcr_seq(T) + 1;
        if (i == n) return k;
        T += k * k * k;
    }
}
