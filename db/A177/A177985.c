/*
 * A177985  A177983(n) - A177961(n).
 * https://oeis.org/A177985
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign, easy
 * Formula:   a(n) = A177983(n) - A177961(n); A177983(1)=3, A177961(1)=2,
 *            otherwise A177983(n) = (lpf(2n-1)+lpf(2n+3))/2 and A177961(n) =
 *            (lpf(2n-1)+lpf(2n+1))/2, where lpf = least prime factor
 * Range:     i8 n <= 63, i16 n <= 80, i32 n <= 80, i64 n <= 80, i128 n <= 80,
 *            big any n
 * Validated: partial, pass, 80 terms through n = 80 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A177985_spf(uint64_t x)
{
    if ((x & 1ULL) == 0) return 2ULL;
    if (x % 3ULL == 0ULL) return 3ULL;
    for (uint64_t p = 5ULL; (unsigned __int128)p * p <= x; p += 2ULL) {
        if (x % p == 0ULL)
            return p;
    }
    return x;
}

seq_t a(idx_t n)
{
    if (n == 1)
        return (seq_t)1;

    uint64_t m = 2ULL * (uint64_t)n;
    uint64_t s1 = A177985_spf(m - 1ULL);
    uint64_t s2 = A177985_spf(m + 1ULL);
    uint64_t s3 = A177985_spf(m + 3ULL);

    seq_t x = ((seq_t)s1 + (seq_t)s3) / 2;
    seq_t y = ((seq_t)s1 + (seq_t)s2) / 2;
    return x - y;
}
