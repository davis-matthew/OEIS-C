/*
 * A368578  Inverse permutation to A368577.
 * https://oeis.org/A368578
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = position of n in the flat table A368577, i.e. a(n) =
 *            sum_{r<w} #{m: A331835(m)=r} + #{m<n: A331835(m)=w}, w =
 *            A331835(n); computed by knapsack counting plus a bitwise rank
 *            count
 * Range:     u8 n <= 118, u16 n <= 4077, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    unsigned B = 0;
    while (B < 64 && (n >> B) != 0) B++;

    /* weight bound: need primes up to w; w is computed from primes, so sieve progressively */
    size_t L = 64;
    uint32_t *vals = NULL;
    uint64_t w = 0;
    for (;;) {
        bool *comp = (bool *)calloc(L + 1, sizeof(bool));
        vals = (uint32_t *)calloc(L + 2, sizeof(uint32_t));
        size_t K = 0;
        vals[K++] = 1;
        for (size_t i = 2; i <= L; i++) {
            if (!comp[i]) {
                vals[K++] = (uint32_t)i;
                for (size_t j = i * i; j <= L; j += i) comp[j] = true;
            }
        }
        free(comp);
        if (K >= B) {
            w = 0;
            for (unsigned k = 0; k < B; k++)
                if ((n >> k) & 1) w += vals[k];
            if (w <= L) break;
        }
        free(vals);
        L *= 2;
    }
    size_t W = (size_t)w;

    /* total count of rows below w: knapsack over all values <= w */
    seq_t *cnt = mem_new(seq_t, W + 1);
    cnt[0] = 1;
    for (size_t k = 0; vals[k] != 0 && vals[k] <= W; k++) {
        size_t v = vals[k];
        for (size_t s = W; s >= v; s--) cnt[s] += cnt[s - v];
    }
    seq_t res = 0;
    for (size_t r = 0; r < W; r++) res += cnt[r];
    mem_free(cnt);

    /* ways[k][s]: subsets of first k values summing to s */
    size_t stride = W + 1;
    seq_t *ways = mem_new(seq_t, (size_t)(B + 1) * stride);
    ways[0] = 1;
    for (unsigned k = 0; k < B; k++) {
        size_t v = vals[k];
        for (size_t s = 0; s <= W; s++) {
            seq_t x = ways[(size_t)k * stride + s];
            if (s >= v) x += ways[(size_t)k * stride + s - v];
            ways[(size_t)(k + 1) * stride + s] = x;
        }
    }
    uint64_t rem = w;
    for (unsigned k = B; k-- > 0;) {
        if ((n >> k) & 1) {
            res += ways[(size_t)k * stride + (size_t)rem];
            rem -= vals[k];
        }
    }
    mem_free(ways);
    free(vals);
    return res;
}
