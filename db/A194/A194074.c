/*
 * A194074  Natural fractal sequence of A194073.
 * https://oeis.org/A194074
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 1 + n - b(k), where b(k) = 1 + floor(3*k^2/4) (A194073)
 *            and b(k) is the largest such term <= n
 * Range:     u8 n <= 90, u16 n <= 90, u32 n <= 90, u64 n <= 90, u128 n <= 90,
 *            big any n
 * Validated: partial, pass, 90 terms through n = 90 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

typedef unsigned __int128 A194074_u128;

static A194074_u128 A194074_b(idx_t k)
{
    A194074_u128 t = (A194074_u128)k * (A194074_u128)k;
    t = t * 3 / 4;
    return t + 1;
}

seq_t a(idx_t n)
{
    idx_t lo = 1, hi = ((idx_t)1) << 33; /* b(lo) <= n, b(hi) > n */
    while (lo + 1 < hi)
    {
        idx_t mid = lo + (hi - lo) / 2;
        if (A194074_b(mid) <= (A194074_u128)n)
            lo = mid;
        else
            hi = mid;
    }
    A194074_u128 off = (A194074_u128)n - A194074_b(lo) + 1;
    return (seq_t)off;
}
