/*
 * A194067  Natural interspersion of A087483; a rectangular array, by
 *          antidiagonals.
 * https://oeis.org/A194067
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   natural interspersion of s(k) = A087483(k-1) = 1 + floor(k^2/3).
 *            Row r lists s(k)+r-1 over those k whose block length L_k =
 *            s(k+1)-s(k) >= r. T(r,c) uses the c-th such k; a(n) = T(r,c) on
 *            antidiagonals, r = position in diagonal, c = d+1-r
 * Range:     u8 n <= 69, u16 n <= 69, u32 n <= 69, u64 n <= 69, u128 n <= 69,
 *            big any n
 * Validated: partial, pass, 69 terms through n = 69 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A194067_s(seq_t k)
{
    return k * k / 3 + 1;
}

static seq_t A194067_len(seq_t k)
{
    return A194067_s(k + 1) - A194067_s(k);
}

static idx_t A194067_tri(idx_t d)
{
    return (d % 2 == 0) ? (d / 2) * (d + 1) : d * ((d + 1) / 2);
}

seq_t a(idx_t n)
{
    /* find diagonal d: tri(d-1) < n <= tri(d) */
    idx_t lo = 1, hi = 6200000000ULL;
    while (lo < hi)
    {
        idx_t mid = lo + (hi - lo) / 2;
        if (A194067_tri(mid) >= n)
            hi = mid;
        else
            lo = mid + 1;
    }
    idx_t d = lo;
    idx_t i = n - A194067_tri(d - 1);
    idx_t r = i;
    idx_t c = d + 1 - i;

    /* smallest k with block length >= r */
    seq_t k = 1;
    if (r > 6)
        k = (seq_t)r * 3 / 2 - 4;
    while (A194067_len(k) < (seq_t)r)
        k++;

    k += (seq_t)(c - 1);
    return A194067_s(k) + (seq_t)r - 1;
}
