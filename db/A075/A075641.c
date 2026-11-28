/*
 * A075641  Initial terms of groups in A075639.
 * https://oeis.org/A075641
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search/simulation. A075639 arranges 1 and the primes into
 *            groups, and group n has n terms. Group 1 = {1}. For n >= 2,
 *            group n takes the n-1 smallest unused primes, then the smallest
 *            unused prime after them that makes the group sum composite.
 *            Skipped primes stay unused for later groups. a(n) = fir...
 * Range:     u8 n <= 10, u16 n <= 47, u32 n <= 47, u64 n <= 47, u128 n <= 47,
 *            big any n
 * Validated: partial, pass, 47 terms through n = 47 (2026-11-21)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "../utils/is_prime_u64.h"

static uint64_t *cache_vals = NULL;
static idx_t cache_n = 0;

static int simulate(idx_t N, uint64_t lim, uint64_t *res)
{
    char *comp = (char *)malloc((size_t)lim + 1);
    if (!comp) return 0;
    memset(comp, 0, (size_t)lim + 1);
    size_t m = 0;
    uint64_t i, j;
    for (i = 2; i <= lim; i++) {
        if (!comp[i]) {
            m++;
            for (j = i * i; j <= lim; j += i) comp[j] = 1;
        }
    }
    uint64_t *P = (uint64_t *)malloc((m ? m : 1) * sizeof(uint64_t));
    char *used = (char *)malloc(m ? m : 1);
    if (!P || !used) { free(comp); free(P); free(used); return 0; }
    memset(used, 0, m ? m : 1);
    {
        size_t k = 0;
        for (i = 2; i <= lim; i++) if (!comp[i]) P[k++] = i;
    }
    free(comp);

    res[1] = 1;
    size_t ptr = 0;
    int ok = 1;
    idx_t g;
    for (g = 2; g <= N && ok; g++) {
        while (ptr < m && used[ptr]) ptr++;
        if (ptr >= m) { ok = 0; break; }
        res[g] = P[ptr];
        uint64_t sum = 0;
        idx_t cnt = 0;
        size_t q = ptr;
        while (cnt < g - 1) {
            if (q >= m) { ok = 0; break; }
            if (!used[q]) { used[q] = 1; sum += P[q]; cnt++; }
            q++;
        }
        if (!ok) break;
        for (;;) {
            if (q >= m) { ok = 0; break; }
            if (!used[q] && !is_prime_u64(sum + P[q])) { used[q] = 1; break; }
            q++;
        }
    }
    free(P);
    free(used);
    return ok;
}

seq_t a(idx_t n)
{
    if (n == 1) return (seq_t)1;
    if (n > cache_n) {
        idx_t N = n;
        uint64_t K = (uint64_t)N * (N + 1) / 2 + 64;
        unsigned lg = 0;
        { uint64_t t = K; while (t > 1) { t >>= 1; lg++; } }
        uint64_t lim = K * (uint64_t)(lg + 2) + 100;
        uint64_t *res = (uint64_t *)malloc((size_t)(N + 1) * sizeof(uint64_t));
        while (!simulate(N, lim, res)) lim *= 2;
        free(cache_vals);
        cache_vals = res;
        cache_n = N;
    }
    return (seq_t)cache_vals[n];
}
