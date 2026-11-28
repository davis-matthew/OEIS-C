/*
 * A163772  Triangle interpolating the swinging factorial (A056040) restricted
 *          to odd indices with its binomial inverse. Triangle read by rows.
 *          For n >= 0, k >= 0.
 * https://oeis.org/A163772
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = Sum_{i=k..n} (-1)^(n-i)*binomial(n-k,n-i)*(2i+1)$, with
 *            (2i+1)$ = (2i+1)*binomial(2i,i) (A056040); a(m) is the triangle
 *            read by rows; binomials from Pascal's triangle (sums only, exact mod 2^w)
 * Range:     u8 n <= 10, u16 n <= 39, u32 n <= 134, u64 n <= 525,
 *            u128 n <= 1274, big any n
 * Validated: full, pass, 1275 terms through n = 1274 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t m)
{
    idx_t r = 0;
    while ((idx_t)((r + 1) * (r + 2) / 2) <= m) r++;
    idx_t k = m - r * (r + 1) / 2;
    idx_t d = r - k;

    idx_t N = 2 * r;                                  /* Pascal rows 0..N */
    seq_t *P = mem_new(seq_t, (size_t)((N + 1) * (N + 2) / 2));
#define A163772_C(x, y) P[(x) * ((x) + 1) / 2 + (y)]
    for (idx_t x = 0; x <= N; x++) {
        A163772_C(x, 0) = 1;
        A163772_C(x, x) = 1;
        for (idx_t y = 1; y < x; y++) A163772_C(x, y) = A163772_C(x - 1, y - 1) + A163772_C(x - 1, y);
    }
    seq_t pos = (seq_t)0, neg = (seq_t)0;
    for (idx_t j = 0; j <= d; j++) {
        idx_t i = r - j;
        seq_t term = A163772_C(d, j) * A163772_C(2 * i, i) * (seq_t)(2 * i + 1);
        if (j & 1U) neg = neg + term;
        else pos = pos + term;
    }
#undef A163772_C
    mem_free(P);
    return pos - neg;
}
