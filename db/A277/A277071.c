/*
 * A277071  Numbers n for which A277070(n) does not equal A237442(n).
 * https://oeis.org/A277071
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th number m such that the greedy 3-smooth partition
 *            length of m differs from the least number of 3-smooth addends of
 *            m (A277070(m) != A237442(m)); computed by DP + greedy sieve
 * Range:     u8 n <= 22, u16 n <= 3000, u32 n <= 3000, u64 n <= 3000,
 *            u128 n <= 3000, big any n
 * Validated: full, pass, 3000 terms through n = 3000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

static seq_t *A277071_terms = NULL;
static size_t A277071_cnt = 0;
static size_t A277071_lim = 0;

static void A277071_build(size_t L)
{
    size_t *coins = (size_t *)malloc((L + 2) * sizeof(size_t));
    size_t nc = 0;
    for (size_t p = 1; p <= L; p *= 2)
        for (size_t v = p; v <= L; v *= 3)
            coins[nc++] = v;
    /* sort ascending (insertion sort; list is small) */
    for (size_t i = 1; i < nc; ++i) {
        size_t k = coins[i], j = i;
        while (j > 0 && coins[j - 1] > k) { coins[j] = coins[j - 1]; --j; }
        coins[j] = k;
    }
    unsigned *mn = (unsigned *)malloc((L + 1) * sizeof(unsigned));
    unsigned *gr = (unsigned *)malloc((L + 1) * sizeof(unsigned));
    for (size_t i = 0; i <= L; ++i) mn[i] = (unsigned)(L + 1);
    mn[0] = 0;
    gr[0] = 0;
    for (size_t c = 0; c < nc; ++c) {
        size_t coin = coins[c];
        for (size_t i = coin; i <= L; ++i) {
            unsigned cand = mn[i - coin] + 1;
            if (cand < mn[i]) mn[i] = cand;
        }
    }
    seq_t *res = mem_new(seq_t, L + 1);
    size_t cnt = 0;
    size_t ptr = 0;
    for (size_t m = 1; m <= L; ++m) {
        while (ptr + 1 < nc && coins[ptr + 1] <= m) ++ptr;
        gr[m] = gr[m - coins[ptr]] + 1;
        if (gr[m] != mn[m]) {
            res[cnt++] = (seq_t)m;
        }
    }
    mem_free(A277071_terms);
    A277071_terms = res;
    A277071_cnt = cnt;
    A277071_lim = L;
    free(coins);
    free(mn);
    free(gr);
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    while (A277071_cnt < (size_t)n) {
        size_t L = A277071_lim ? A277071_lim * 2 : 4096;
        A277071_build(L);
    }
    return A277071_terms[(size_t)n - 1];
}
