/*
 * A025075  a(n) = s(1)*t(n+1) + s(2)*t(n) + ... + s(k)*t(n-k+2), where k =
 *          floor((n+1)/2), s = A023532, t = A023533.
 * https://oeis.org/A025075
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=1..floor((n+1)/2)} A023532(k)*A023533(n-k+2);
 *            A023533 is nonzero only at tetrahedral numbers, so loop over
 *            those in range
 * Range:     u8 n <= 5000, u16 n <= 5000, u32 n <= 5000, u64 n <= 5000,
 *            u128 n <= 5000, big any n
 * Validated: full, pass, 5000 terms through n = 5000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

typedef unsigned __int128 a025075_u128;

static int A025075_is_sq(a025075_u128 x)
{
    uint64_t lo = 0, hi = (uint64_t)1 << 34;
    while (lo < hi) {
        uint64_t mid = lo + (hi - lo) / 2;
        a025075_u128 sq = (a025075_u128)mid * mid;
        if (sq == x) return 1;
        if (sq < x) lo = mid + 1; else hi = mid;
    }
    return (a025075_u128)lo * lo == x;
}

static int A025075_s(a025075_u128 k)
{
    return A025075_is_sq(8 * k + 9) ? 0 : 1;
}

seq_t a(idx_t n)
{
    a025075_u128 N = (a025075_u128)n;
    a025075_u128 K = (N + 1) / 2;
    a025075_u128 lo = N + 2 - K;   /* smallest t index */
    a025075_u128 hi = N + 1;       /* largest t index */
    unsigned long long cnt = 0;
    for (a025075_u128 m = 0;; m++) {
        a025075_u128 T = m * (m + 1) * (m + 2) / 6;
        if (T > hi) break;
        if (T >= lo) {
            a025075_u128 k = N + 2 - T;
            cnt += (unsigned long long)A025075_s(k);
        }
    }
    return (seq_t)cnt;
}
