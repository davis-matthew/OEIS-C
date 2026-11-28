/*
 * A131856  Numbers m such that z(m)=(0,1) with z as defined in A131851.
 * https://oeis.org/A131856
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m >= 0 with Re(z(m)) = A131851(m) = 0 and Im(z(m)) =
 *            A131852(m) = 1, where z(0)=(0,0), z(m) = z(floor(m/2))*i + (m
 *            mod 2, 0); found by a linear scan with a cached position
 * Range:     u8 n <= 24, u16 n <= 3920, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static void A131856_z(idx_t m, long long *re, long long *im)
{
    int top = 0;
    idx_t t = m;
    while ((t >>= 1) != 0)
        ++top;
    long long r = 0, i = 0;
    int k;
    if (m == 0) {
        *re = 0;
        *im = 0;
        return;
    }
    for (k = top; k >= 0; --k) {
        long long bit = (long long)((m >> k) & 1u);
        long long nr = -i + bit;
        long long ni = r;
        r = nr;
        i = ni;
    }
    *re = r;
    *im = i;
}

seq_t a(idx_t n)
{
    static idx_t cache_n = 0;   /* index of last found term */
    static idx_t cache_m = 0;   /* its value */

    idx_t cnt, m;
    if (cache_n == 0 || n < cache_n) {
        cnt = 0;
        m = 0;
    } else {
        cnt = cache_n;
        m = cache_m;
    }
    while (cnt < n) {
        long long re, im;
        ++m;
        A131856_z(m, &re, &im);
        if (re == 0 && im == 1)
            ++cnt;
    }
    cache_n = cnt;
    cache_m = m;
    return (seq_t)m;
}
