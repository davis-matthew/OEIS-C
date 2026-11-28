/*
 * A320525  Triangle read by rows: T(n,k) = number of chiral pairs of color
 *          patterns (set partitions) in a row of length n using exactly k
 *          colors (subsets).
 * https://oeis.org/A320525
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl, easy
 * Formula:   T(n,k) = (S2(n,k) - B(n,k))/2, S2 = Stirling2, B(n,k) = k B(n-2,k) + B(n-2,k-1) + B(n-2,k-2)
 *            (n >= 2), B(n,k) = [n = k] for n < 2; rows n >= 1, k = 1..n (exact)
 * Range:     u8 n <= 30, u16 n <= 58, u32 n <= 141, u64 n <= 358,
 *            u128 n <= 958, big any n
 * Validated: full, pass, 1275 terms through n = 1275 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

static bn *S = NULL, *B = NULL;
static uint64_t R = 0;

static void build(uint64_t NR)
{
    uint64_t W = NR + 1;
    if (S) { for (uint64_t i = 0; i < (R + 1) * (R + 1); i++) { bn_free(&S[i]); bn_free(&B[i]); } free(S); free(B); }
    S = (bn *)calloc(W * W, sizeof(bn)); B = (bn *)calloc(W * W, sizeof(bn));
    bn t = {0};
    for (uint64_t i = 0; i < W * W; i++) { bn_set_u64(&S[i], 0); bn_set_u64(&B[i], 0); }
    bn_set_u64(&S[0], 1);
    for (uint64_t n = 1; n <= NR; n++)
        for (uint64_t k = 1; k <= n; k++) {
            bn_copy(&t, &S[(n - 1) * W + k]); bn_mul_u64(&t, k);
            bn_add(&S[n * W + k], &t, &S[(n - 1) * W + k - 1]);
        }
    bn_set_u64(&B[0], 1);                          /* B(0,0) = 1 */
    if (NR >= 1) bn_set_u64(&B[1 * W + 1], 1);      /* B(1,1) = 1 */
    for (uint64_t n = 2; n <= NR; n++)
        for (uint64_t k = 0; k <= n; k++) {
            bn_copy(&t, &B[(n - 2) * W + k]); bn_mul_u64(&t, k);
            if (k >= 1) bn_add(&t, &t, &B[(n - 2) * W + k - 1]);
            if (k >= 2) bn_add(&t, &t, &B[(n - 2) * W + k - 2]);
            bn_copy(&B[n * W + k], &t);
        }
    bn_free(&t);
    R = NR;
}

seq_t a(idx_t idx)
{
    uint64_t N = (uint64_t)idx, n = 1;
    while (n * (n + 1) / 2 < N) n++;
    uint64_t k = N - n * (n - 1) / 2;
    if (n > R) build(n < 2 * R ? 2 * R : (n < 16 ? 16 : n));
    uint64_t W = R + 1;
    bn t = {0};
    bn_sub(&t, &S[n * W + k], &B[n * W + k]);
    bn_shr(&t, 1);
    seq_t v = bn_to_seq(&t);
    bn_free(&t);
    return v;
}
