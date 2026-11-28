/*
 * A106270  Inverse of number triangle A106268; triangle T(n,k), 0 <= k <= n.
 * https://oeis.org/A106270
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  easy, sign, tabl
 * Formula:   T(n,n) = 1, T(n,k) = -Catalan(n-k) for k < n (Catalan by its convolution)
 * Range:     i8 n <= 20, i16 n <= 65, i32 n <= 209, i64 n <= 665,
 *            i128 n <= 1325, big any n
 * Validated: full, pass, 1326 terms through n = 1325 (2026-11-25)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

static seq_t *CT = NULL;
static uint64_t ncat = 0;

static seq_t cat(uint64_t m)
{
    if (m >= ncat) {
        uint64_t nn = ncat ? 2 * ncat : 64;
        while (nn <= m) nn *= 2;
        mem_free(CT);
        CT = mem_new(seq_t, nn);
        CT[0] = 1;
        for (uint64_t i = 1; i < nn; i++) { seq_t s = 0; for (uint64_t k = 0; k < i; k++) s += CT[k] * CT[i - 1 - k]; CT[i] = s; }
        ncat = nn;
    }
    return CT[m];
}

seq_t a(idx_t idx)
{
    uint64_t N = (uint64_t)idx, n = 0;
    while ((n + 1) * (n + 2) / 2 <= N) n++;
    uint64_t k = N - n * (n + 1) / 2;
    return k == n ? (seq_t)1 : (seq_t)0 - cat(n - k);
}
