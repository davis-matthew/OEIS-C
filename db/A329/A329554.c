/*
 * A329554  Smallest MM-number of a set of n nonempty sets with no singletons.
 * https://oeis.org/A329554
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Product_{i = 1..n} prime(A120944(i)), a(0) = 1
 * Range:     u8 n <= 1, u16 n <= 3, u32 n <= 5, u64 n <= 10, u128 n <= 15,
 *            big any n
 * Validated: partial, pass, 16 terms through n = 15 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t *a329554_cache = NULL;
static size_t a329554_cnt = 0;

static bool a329554_is_cs(idx_t k)
{
    int distinct = 0;
    for (idx_t p = 2; p * p <= k; p++) {
        if (k % p == 0) {
            k /= p;
            if (k % p == 0) return false;
            distinct++;
        }
    }
    if (k > 1) distinct++;
    return distinct >= 2;
}

seq_t a(idx_t n)
{
    if ((size_t)n < a329554_cnt) return a329554_cache[n];
    size_t N = (size_t)n;
    idx_t *c = (idx_t *)malloc((N + 1) * sizeof(idx_t));
    if (!c) exit(EXIT_FAILURE);
    size_t found = 0;
    idx_t k = 5;
    while (found < N) {
        k++;
        if (a329554_is_cs(k)) c[found++] = k;
    }
    idx_t need = N ? c[N - 1] : 1;

    idx_t L = 128;
    idx_t *pr = NULL;
    size_t pc = 0;
    for (;;) {
        unsigned char *comp = (unsigned char *)calloc((size_t)L + 1, 1);
        if (!comp) exit(EXIT_FAILURE);
        for (idx_t i = 2; i * i <= L; i++)
            if (!comp[i])
                for (idx_t j = i * i; j <= L; j += i) comp[j] = 1;
        size_t cnt = 0;
        for (idx_t i = 2; i <= L; i++) if (!comp[i]) cnt++;
        if (cnt >= (size_t)need) {
            pr = (idx_t *)malloc((cnt + 1) * sizeof(idx_t));
            if (!pr) exit(EXIT_FAILURE);
            size_t t = 0;
            for (idx_t i = 2; i <= L; i++) if (!comp[i]) pr[t++] = i;
            pc = cnt;
            free(comp);
            break;
        }
        free(comp);
        L *= 2;
    }
    (void)pc;

    seq_t *nc = mem_new(seq_t, N + 1);
    seq_t prod = 1;
    nc[0] = prod;
    for (size_t i = 1; i <= N; i++) {
        prod = prod * (seq_t)pr[c[i - 1] - 1];
        nc[i] = prod;
    }
    free(pr);
    free(c);
    if (a329554_cache) mem_free(a329554_cache);
    a329554_cache = nc;
    a329554_cnt = N + 1;
    return a329554_cache[n];
}
