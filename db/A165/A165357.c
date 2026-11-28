/*
 * A165357  Left-justified Wythoff array, read by descending antidiagonals.
 * https://oeis.org/A165357
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   row n = row n of Wythoff array A035513, extended backward by the
 *            reverse Fibonacci recurrence to the pair (a,b) with a>b>=0;
 *            T(n,k) read by descending antidiagonals (T(1,1) first)
 * Range:     u8 n <= 92, u16 n <= 326, u32 n <= 1177, u64 n <= 4466,
 *            u128 n <= 11325, big any n
 * Validated: full, pass, 11325 terms through n = 11325 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <math.h>

static unsigned __int128 a165357_isqrt128(unsigned __int128 v)
{
    unsigned __int128 s = (unsigned __int128)sqrt((double)v);
    while (s * s > v) --s;
    while ((s + 1) * (s + 1) <= v) ++s;
    return s;
}

seq_t a(idx_t n)
{
    /* find antidiagonal d with d(d-1)/2 < n <= d(d+1)/2 */
    uint64_t d = (uint64_t)sqrt(2.0 * (double)n);
    if (d < 1) d = 1;
    while (d > 1 && (unsigned __int128)d * (d - 1) / 2 >= (unsigned __int128)n) --d;
    while ((unsigned __int128)d * (d + 1) / 2 < (unsigned __int128)n) ++d;
    uint64_t j = (uint64_t)(n - (idx_t)((unsigned __int128)d * (d - 1) / 2));
    uint64_t row = j;
    uint64_t col = d + 1 - j;

    /* floor(row*phi) = floor((row + sqrt(5 row^2)) / 2) */
    unsigned __int128 r = row;
    uint64_t f = (uint64_t)((r + a165357_isqrt128(5 * r * r)) / 2);

    uint64_t p = f + row - 1;
    uint64_t q = 2 * f + row - 1;
    /* reverse until the previous pair would be negative */
    while (q >= p) {
        uint64_t pa = q - p;
        uint64_t pb = p;
        p = pa;
        q = pb;
        /* now (p,q) is the previous pair; check whether one more step is possible */
        if (q < p) break;
    }
    /* (p,q) is the first pair with p>q>=0 or the loop ended on it */
    seq_t x = (seq_t)p, y = (seq_t)q;
    for (uint64_t k = 1; k < col; ++k) {
        seq_t t = x + y;
        x = y;
        y = t;
    }
    return x;
}
