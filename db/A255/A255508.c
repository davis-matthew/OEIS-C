/*
 * A255508  Partial sums of A255437.
 * https://oeis.org/A255508
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=1..n} A255437(i); with m the block containing
 *            index n, a(n) = m(m-1)/2 + (m = k^2 ? j^2 : m), j = offset of n
 *            within the block for m (found by binary search)
 * Range:     u8 n <= 28, u16 n <= 532, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>

static idx_t A255508_isqrt(idx_t n)
{
    idx_t low = 0, high = (idx_t)1 << 32;
    while (low < high) {
        idx_t mid = (low + high + 1) >> 1;
        if (mid <= n / mid) low = mid;
        else high = mid - 1;
    }
    return low;
}

static idx_t A255508_C(idx_t m)
{
    idx_t s = A255508_isqrt(m);
    return m + s * (s - 1) / 2;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    idx_t low = 1, high = n;
    while (low < high) {
        idx_t mid = low + ((high - low) >> 1);
        if (A255508_C(mid) >= n) high = mid;
        else low = mid + 1;
    }
    idx_t m = low;
    idx_t s = A255508_isqrt(m);
    seq_t base = ((seq_t)m - 1) * (seq_t)m / 2;
    if (s * s == m) {
        seq_t off = (seq_t)(n - A255508_C(m - 1));
        return base + off * off;
    }
    return base + (seq_t)m;
}
