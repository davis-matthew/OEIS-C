/*
 * A129677  Inverse permutation to A129676.
 * https://oeis.org/A129677
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = position k of n in permutation A129676 (inverse
 *            permutation); computed by simulating the swaps of A129676 and
 *            locating n
 * Range:     u8 n <= 253, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

static inline unsigned A129677_pc(uint64_t x)
{
    unsigned c = 0;
    while (x) { x &= x - 1; ++c; }
    return c;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    idx_t M = n + 256;
    idx_t *od = (idx_t *)malloc((M + 2) * sizeof(idx_t));
    if (!od) return 0;
    idx_t num = 1, count = 1;
    od[1] = 1;
    while (count < M + 1) {
        ++num;
        if (A129677_pc((uint64_t)num) & 1u) od[++count] = num;
    }
    idx_t *perm = (idx_t *)malloc((M + 1) * sizeof(idx_t));
    if (!perm) { free(od); return 0; }
    for (idx_t i = 1; i <= M; ++i) perm[i] = i;
    for (idx_t i = 1; i <= M; ++i) {
        idx_t g = od[i + 1] - od[i] - 1;
        if (g > i - 1) g = i - 1;
        idx_t j = i - g;
        idx_t t = perm[i]; perm[i] = perm[j]; perm[j] = t;
    }
    idx_t res = 0;
    for (idx_t k = 1; k <= M; ++k) {
        if (perm[k] == n) { res = k; break; }
    }
    free(perm);
    free(od);
    return (seq_t)res;
}
