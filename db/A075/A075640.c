/*
 * A075640  Sums of groups in A075639.
 * https://oeis.org/A075640
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search/simulation. Group 1 is {1}. Group n (n>=2) holds n primes
 *            not used before: the n-1 smallest unused primes, then the
 *            smallest unused prime that makes the group's sum composite. a(n)
 *            = sum of group n
 * Range:     u8 n <= 5, u16 n <= 26, u32 n <= 37, u64 n <= 37, u128 n <= 37,
 *            big any n
 * Validated: partial, pass, 37 terms through n = 37 (2026-11-21)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "../utils/is_prime_u64.h"

static uint64_t *g_cache = NULL;
static idx_t g_cache_n = 0;

static uint64_t *sieve_upto(uint64_t lim, size_t *cnt)
{
    char *comp = (char *)malloc((size_t)lim + 1);
    memset(comp, 0, (size_t)lim + 1);
    size_t c = 0;
    for (uint64_t i = 2; i <= lim; i++) {
        if (!comp[i]) {
            c++;
            for (uint64_t j = i * i; j <= lim; j += i) comp[j] = 1;
        }
    }
    uint64_t *pr = (uint64_t *)malloc((c + 1) * sizeof(uint64_t));
    size_t k = 0;
    for (uint64_t i = 2; i <= lim; i++) if (!comp[i]) pr[k++] = i;
    free(comp);
    *cnt = c;
    return pr;
}

/* returns true on success, filling res[1..N] */
static bool run(idx_t N, uint64_t lim, uint64_t *res)
{
    size_t np;
    uint64_t *pr = sieve_upto(lim, &np);
    char *used = (char *)malloc(np + 1);
    memset(used, 0, np + 1);
    size_t lo = 0;
    bool ok = true;
    res[1] = 1;
    for (idx_t g = 2; g <= N && ok; g++) {
        uint64_t sum = 0;
        idx_t taken = 0;
        size_t idx = lo;
        while (taken < g - 1) {
            while (idx < np && used[idx]) idx++;
            if (idx >= np) { ok = false; break; }
            used[idx] = 1;
            sum += pr[idx];
            taken++;
            idx++;
        }
        if (!ok) break;
        while (lo < np && used[lo]) lo++;
        size_t j = lo;
        for (;;) {
            while (j < np && used[j]) j++;
            if (j >= np) { ok = false; break; }
            if (!is_prime_u64(sum + pr[j])) break;
            j++;
        }
        if (!ok) break;
        used[j] = 1;
        sum += pr[j];
        while (lo < np && used[lo]) lo++;
        res[g] = sum;
    }
    free(used);
    free(pr);
    return ok;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    if (n > g_cache_n) {
        idx_t N = n;
        if (N < 2 * g_cache_n) N = 2 * g_cache_n;
        if (N < 64) N = 64;
        uint64_t *res = (uint64_t *)malloc((size_t)(N + 1) * sizeof(uint64_t));
        uint64_t need = (uint64_t)N * (N + 1) / 2 + 2 * (uint64_t)N + 64;
        uint64_t lim = need * 8 + 1000;
        while (!run(N, lim, res)) lim *= 2;
        free(g_cache);
        g_cache = res;
        g_cache_n = N;
    }
    return (seq_t)g_cache[n];
}
