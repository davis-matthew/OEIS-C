/*
 * A060921  Bisection of Fibonacci triangle A037027: odd-indexed members of
 *          column sequences of A037027 (not counting leading zeros).
 * https://oeis.org/A060921
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy, tabl
 * Formula:   G.f. 1/(1-(3+2*y)*x+(1+y)^2*x^2), i.e. T(n,m) = 3*T(n-1,m) +
 *            2*T(n-1,m-1) - T(n-2,m) - 2*T(n-2,m-1) - T(n-2,m-2), T(0,0)=1,
 *            read by rows
 * Range:     u8 n <= 15, u16 n <= 44, u32 n <= 44, u64 n <= 44, u128 n <= 44,
 *            big any n
 * Validated: partial, pass, 45 terms through n = 44 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t r = 0;
    while (((r + 1) * (r + 2)) / 2 <= n) r++;
    idx_t m = n - (r * (r + 1)) / 2;
    size_t w = (size_t)r + 1;
    seq_t *P = mem_new(seq_t, 3 * w);
    if (!P) return 0;
    P[0] = 1;
    for (size_t i = 1; i <= (size_t)r; i++) {
        seq_t *cur = P + (i % 3) * w;
        seq_t *p1 = P + ((i + 2) % 3) * w;
        seq_t *p2 = P + ((i + 1) % 3) * w;
        for (size_t j = 0; j < w; j++) cur[j] = 0;
        for (size_t j = 0; j <= i; j++) {
            seq_t pos = 3 * p1[j];
            if (j > 0) pos += 2 * p1[j - 1];
            seq_t neg = 0;
            if (i >= 2) {
                neg = p2[j];
                if (j >= 1) neg += 2 * p2[j - 1];
                if (j >= 2) neg += p2[j - 2];
            }
            cur[j] = pos - neg;
        }
    }
    seq_t res = P[(size_t)(r % 3) * w + (size_t)m];
    mem_free(P);
    return res;
}
