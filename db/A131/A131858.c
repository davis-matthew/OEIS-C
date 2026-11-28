/*
 * A131858  Numbers m such that z(m)=(1,0) with z as defined in A131851.
 * https://oeis.org/A131858
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m >= 1 with z(m) = (1,0), where z(0)=(0,0), z(m) =
 *            z(floor(m/2))*i + (m mod 2, 0); found by a linear search
 * Range:     u8 n <= 24, u16 n <= 3920, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A131858_is_term(idx_t m)
{
    long long re = 0, im = 0;
    int k = 63;
    while (k >= 0 && ((m >> k) & 1u) == 0)
        --k;
    for (; k >= 0; --k) {
        long long bit = (long long)((m >> k) & 1u);
        long long nr = -im + bit;
        long long ni = re;
        re = nr;
        im = ni;
    }
    return re == 1 && im == 0;
}

seq_t a(idx_t n)
{
    idx_t count = 0;
    idx_t m = 0;
    while (count < n) {
        ++m;
        if (A131858_is_term(m))
            ++count;
    }
    return (seq_t)m;
}
