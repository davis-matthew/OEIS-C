/*
 * A194869  Rectangular array, by antidiagonals: row n gives the positions of
 *          n in the fractal sequence A194868; an interspersion.
 * https://oeis.org/A194869
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   antidiagonal d, i-th entry (i=1..d) is T(r,c) with r=i, c=d+1-i;
 *            T(r,c) = position of the c-th r in the fractal sequence A194868
 *            = m(m-1)/2 + (index of r in row m of A194868), where m=r+c-1
 *            (each row m>=r contains r exactly once). Row order: increasing
 *            {-k(1+sqrt3)/2}, done in integer arithmetic
 * Range:     u8 n <= 69, u16 n <= 69, u32 n <= 69, u64 n <= 69, u128 n <= 69,
 *            big any n
 * Validated: partial, pass, 69 terms through n = 69 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>

static unsigned __int128 A194869_isqrt128(unsigned __int128 x)
{
    unsigned __int128 r = 0;
    for (int i = 63; i >= 0; --i) {
        unsigned __int128 trial = r | ((unsigned __int128)1 << i);
        if (trial * trial <= x)
            r = trial;
    }
    return r;
}

seq_t a(idx_t n)
{
    static int init = 0;
    static unsigned __int128 A = 0, twoQ = 0;
    if (!init) {
        unsigned __int128 Q = ((unsigned __int128)1) << 62;
        unsigned __int128 P = A194869_isqrt128((unsigned __int128)3 * Q * Q);
        A = Q + P;
        twoQ = 2 * Q;
        init = 1;
    }

    /* find antidiagonal d: d(d-1)/2 < n <= d(d+1)/2 */
    idx_t d = 1;
    while ((d * (d + 1)) / 2 < n) d++;
    idx_t i = n - (d * (d - 1)) / 2;   /* 1..d */
    idx_t r = i;
    idx_t c = d + 1 - i;
    idx_t m = r + c - 1;

    unsigned __int128 kr = ((unsigned __int128)r * A) % twoQ;
    idx_t pos = 1;
    for (idx_t k = 1; k <= m; ++k) {
        if (k == r) continue;
        unsigned __int128 kk = ((unsigned __int128)k * A) % twoQ;
        if (kk > kr || (kk == kr && k < r)) pos++;
    }

    seq_t res = (seq_t)m * ((seq_t)m - 1) / 2 + (seq_t)pos;
    return res;
}
