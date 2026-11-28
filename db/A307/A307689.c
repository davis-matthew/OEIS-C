/*
 * A307689  The number of rooted binary trees on n leaves with minimal Colless
 *          index.
 * https://oeis.org/A307689
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, look
 * Formula:   C(n) = min_{1<=a<=n/2} (n - 2a + C(a) + C(n-a)); a(n) = Sum over minimising a of
 *            a(a) a(n-a) (a < n-a) or C(a(a)+1, 2) (a = n-a); a(1) = 1 (exact)
 * Range:     u8 n <= 41, u16 n <= 82, u32 n <= 164, u64 n <= 329,
 *            u128 n <= 658, big any n
 * Validated: full, pass, 4096 terms through n = 4096 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

static bn *A = NULL;
static uint64_t *Cx = NULL, cap = 0;

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    if (N >= cap) {
        uint64_t nc = cap ? 2 * cap : 256;
        while (nc <= N) nc *= 2;
        A = (bn *)realloc(A, nc * sizeof(bn));
        Cx = (uint64_t *)realloc(Cx, nc * sizeof(uint64_t));
        for (uint64_t i = cap; i < nc; i++) { bn z = {0}; A[i] = z; }
        bn t = {0};
        for (uint64_t m = cap ? cap : 1; m < nc; m++) {
            if (m == 1) { bn_set_u64(&A[1], 1); Cx[1] = 0; continue; }
            uint64_t best = UINT64_MAX;
            for (uint64_t x = 1; 2 * x <= m; x++) { uint64_t v = m - 2 * x + Cx[x] + Cx[m - x]; if (v < best) best = v; }
            Cx[m] = best;
            bn_set_u64(&A[m], 0);
            for (uint64_t x = 1; 2 * x <= m; x++) {
                if (m - 2 * x + Cx[x] + Cx[m - x] != best) continue;
                if (2 * x < m) bn_mul(&t, &A[x], &A[m - x]);
                else { bn_copy(&t, &A[x]); bn_add_u64(&t, 1); bn_mul(&t, &t, &A[x]); bn_shr(&t, 1); }
                bn_add(&A[m], &A[m], &t);
            }
        }
        bn_free(&t);
        cap = nc;
    }
    return bn_to_seq(&A[N]);
}
