/*
 * A124795  Number of permutations with given cycle structure, in the prime
 *          factorization order.
 * https://oeis.org/A124795
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   n = Prod prime(i)^k_i encodes k_i cycles of length i; a(n) = S!/Prod (i^k_i k_i!),
 *            S = Sum i k_i (exact)
 * Range:     u8 n <= 16, u16 n <= 28, u32 n <= 42, u64 n <= 78, u128 n <= 150,
 *            big any n
 * Validated: full, pass, 3000 terms through n = 3000 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n, S = 0, idx = 0;
    uint64_t L[64], K[64];
    int c = 0;
    for (uint64_t p = 2; m > 1; p++) {
        int pr = 1;
        for (uint64_t q = 2; q * q <= p; q++) if (p % q == 0) { pr = 0; break; }
        if (!pr) continue;
        idx++;
        if (m % p) continue;
        uint64_t e = 0;
        while (m % p == 0) { m /= p; e++; }
        L[c] = idx; K[c] = e; c++;
        S += idx * e;
    }
    bn x = {0}, d = {0}, q = {0};
    bn_set_u64(&x, 1); bn_set_u64(&d, 1);
    for (uint64_t i = 2; i <= S; i++) bn_mul_u64(&x, i);
    for (int t = 0; t < c; t++) {
        for (uint64_t j = 0; j < K[t]; j++) bn_mul_u64(&d, L[t]);
        for (uint64_t j = 2; j <= K[t]; j++) bn_mul_u64(&d, j);
    }
    bn_divmod(&q, NULL, &x, &d);
    seq_t v = bn_to_seq(&q);
    bn_free(&x); bn_free(&d); bn_free(&q);
    return v;
}
