/*
 * A134570  Array T(n,k) by antidiagonals; T(n,k) = position in row n of k-th
 *          occurrence of the Fibonacci number F(2n+1) in A134566.
 * https://oeis.org/A134570
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   Array T(n,k) read by antidiagonals (row n ascending, k
 *            descending). Row 1: T(1,k) = k + floor(k*phi) (A001950). Row
 *            n>=2: T(n,k) = Wythoff array entry in column c=2n-3: T(n,k) =
 *            F(c+1)*floor(k*phi) + F(c)*(k-1), phi=(1+sqrt(5))/2
 * Range:     u8 n <= 33, u16 n <= 43, u32 n <= 43, u64 n <= 43, u128 n <= 43,
 *            big any n
 * Validated: partial, pass, 43 terms through n = 43 (2026-11-21)
 * Helpers:   isqrt_u128
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/isqrt_u128.h"

static seq_t A134570_floor_phi(idx_t k)
{
    unsigned __int128 m = (unsigned __int128)k;
    unsigned __int128 s = isqrt_u128(5 * m * m);
    return (seq_t)((m + s) / 2);
}

seq_t a(idx_t n)
{
    idx_t d = 1, rem = n;
    while (rem > d) {
        rem -= d;
        d++;
    }
    idx_t row = rem;
    idx_t k = d + 1 - rem;

    seq_t fl = A134570_floor_phi(k);
    if (row == 1) {
        return (seq_t)k + fl;
    }

    idx_t c = 2 * row - 3;
    seq_t fa = 0, fb = 1;
    for (idx_t i = 0; i < c; i++) {
        seq_t t = fa + fb;
        fa = fb;
        fb = t;
    }
    /* fa = F(c), fb = F(c+1) */
    return fb * fl + fa * ((seq_t)k - 1);
}
