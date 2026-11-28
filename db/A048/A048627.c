/*
 * A048627  Numbers m such that the maximal value of A001222(binomial(m,k))
 *          and the central value A001222(A001405(m)) are identical.
 * https://oeis.org/A048627
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m >= 1 with max_{k} A001222(binomial(m,k)) =
 *            A001222(A001405(m)); found by search using Omega(C(m,k+1)) =
 *            Omega(C(m,k)) + Omega(m-k) - Omega(k+1)
 * Range:     u8 n <= 66, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static unsigned char *A048627_om = 0;
static uint64_t A048627_lim = 0;
static uint64_t *A048627_terms = 0;
static uint64_t A048627_cnt = 0, A048627_cap = 0;
static uint64_t A048627_next = 1;

static void A048627_ensure(uint64_t L) {
    if (L <= A048627_lim) return;
    uint64_t nl = A048627_lim ? A048627_lim * 2 : 1024;
    while (nl < L) nl *= 2;
    free(A048627_om);
    A048627_om = (unsigned char *)malloc(nl + 1);
    uint32_t *spf = (uint32_t *)calloc(nl + 1, sizeof(uint32_t));
    for (uint64_t i = 2; i <= nl; i++) {
        if (spf[i] == 0) {
            for (uint64_t j = i; j <= nl; j += i)
                if (spf[j] == 0) spf[j] = (uint32_t)i;
        }
    }
    A048627_om[0] = 0;
    if (nl >= 1) A048627_om[1] = 0;
    for (uint64_t i = 2; i <= nl; i++)
        A048627_om[i] = (unsigned char)(A048627_om[i / spf[i]] + 1);
    free(spf);
    A048627_lim = nl;
}

static int A048627_check(uint64_t m) {
    A048627_ensure(m + 1);
    int val = 0, mx = 0;
    uint64_t h = m / 2;
    for (uint64_t k = 0; k < h; k++) {
        val += (int)A048627_om[m - k] - (int)A048627_om[k + 1];
        if (val > mx) mx = val;
    }
    return val == mx;
}

seq_t a(idx_t n) {
    while (A048627_cnt < n) {
        uint64_t m = A048627_next++;
        if (A048627_check(m)) {
            if (A048627_cnt == A048627_cap) {
                A048627_cap = A048627_cap ? A048627_cap * 2 : 256;
                A048627_terms = (uint64_t *)realloc(A048627_terms, A048627_cap * sizeof(uint64_t));
            }
            A048627_terms[A048627_cnt++] = m;
        }
    }
    return (seq_t)A048627_terms[n - 1];
}
