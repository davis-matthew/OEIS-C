/*
 * A381810  Array read by downward antidiagonals: A(n,k) is a generalization
 *          of odd columns of A125790 defined in Comments for n > 0, k >= 0.
 * https://oeis.org/A381810
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   not stated
 * Range:     u8 n <= 18, u16 n <= 66, u32 n <= 66, u64 n <= 66, u128 n <= 66,
 *            big any n
 * Validated: partial, pass, 66 terms through n = 66 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

/* Formula (conjectured in OEIS, matches the data):
   A(n,k) = Sum_{j=0..k} A000123(A062383(n)*j+n)*A106400(k-j), n >= 1, k >= 0;
   A000123(m) = A000123(m-1) + A000123(floor(m/2)), A000123(0) = 1.
   The table is read by downward antidiagonals: on antidiagonal d, the p-th
   term (p = 1..d) is A(p, d-p). */
#include <stdint.h>
#include "../utils/mem.h"

static seq_t A381810_a(idx_t n)
{
    /* n >= 1: find antidiagonal d and position p in it */
    idx_t d = 1;
    while ((idx_t)(d * (d + 1) / 2) < n) d++;
    idx_t p = n - d * (d - 1) / 2;   /* 1..d */
    idx_t row = p;
    idx_t k = d - p;

    idx_t P = 1;
    while (P <= row) P <<= 1;        /* smallest power of 2 > row (A062383) */

    idx_t L = P * k + row;
    seq_t *b = mem_new(seq_t, (size_t)L + 1);
    b[0] = (seq_t)1;
    for (idx_t i = 1; i <= L; i++)
        b[i] = b[i - 1] + b[i / 2];

    seq_t pos = (seq_t)0, neg = (seq_t)0;
    for (idx_t j = 0; j <= k; j++) {
        idx_t t = k - j;
        int odd = __builtin_popcountll((unsigned long long)t) & 1;
        seq_t v = b[P * j + row];
        if (odd) neg += v; else pos += v;
    }
    mem_free(b);
    return pos - neg;
}

seq_t a(idx_t n)
{
    return A381810_a(n);
}
