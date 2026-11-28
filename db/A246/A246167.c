/*
 * A246167  Positions where distinct new values of A246271 appear for the
 *          first time.
 * https://oeis.org/A246167
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, more
 * Formula:   a(n) = n-th smallest position m at which a new value of A246271
 *            first appears. Computed by search: DFS over squarefree m <= N
 *            (the first occurrence of any value is squarefree), with a 64-bit
 *            mask giving the parity of 3 mod 4 primes after k+1 prime shifts;
 *            A246271(m) is the lowest zero bit of the...
 * Range:     u8 n <= 8, u16 n <= 16, u32 n <= 25, u64 n <= 25, u128 n <= 25,
 *            big any n
 * Validated: partial, pass, 25 terms through n = 25 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static uint32_t *A246167_pr;
static uint64_t *A246167_pm;
static size_t A246167_cnt;
static uint64_t A246167_N;
static uint64_t A246167_minpos[64];
static uint64_t A246167_res[64];
static int A246167_nres = 0;
static uint64_t A246167_done_N = 0;

static void A246167_rec(uint64_t m, uint64_t mk) {
    uint64_t inv = ~mk;
    if (inv == 0) return;
    int t = 0;
    while (!((inv >> t) & 1ULL)) t++;
    uint64_t cur = A246167_minpos[t];
    if (cur == 0 || m < cur) A246167_minpos[t] = m;
}

static void A246167_dfs(uint64_t cur, uint64_t mask, size_t start) {
    for (size_t i = start; i < A246167_cnt; i++) {
        uint64_t p = A246167_pr[i];
        if (cur > A246167_N / p) break;
        uint64_t m = cur * p;
        uint64_t mk = mask ^ A246167_pm[i];
        A246167_rec(m, mk);
        A246167_dfs(m, mk, i + 1);
    }
}

static void A246167_compute(uint64_t N) {
    uint64_t L = N + 200000ULL;
    unsigned char *sv = (unsigned char *)calloc((size_t)L + 1, 1);
    size_t cap = 1024, all = 0;
    uint32_t *pr = (uint32_t *)malloc(cap * sizeof(uint32_t));
    for (uint64_t i = 2; i <= L; i++) {
        if (!sv[i]) {
            if (all == cap) { cap *= 2; pr = (uint32_t *)realloc(pr, cap * sizeof(uint32_t)); }
            pr[all++] = (uint32_t)i;
            if (i * i <= L)
                for (uint64_t j = i * i; j <= L; j += i) sv[j] = 1;
        }
    }
    free(sv);
    uint64_t *pm = (uint64_t *)malloc(all * sizeof(uint64_t));
    uint64_t cur = 0;
    for (size_t i = all; i-- > 0;) {
        pm[i] = cur;
        /* pm[i] bit k = (prime i+k+1) % 4 == 3 */
        cur = (cur << 1) | (uint64_t)((pr[i] & 3u) == 3u ? 1 : 0);
    }
    size_t cn = 0;
    while (cn < all && pr[cn] <= N) cn++;
    A246167_pr = pr; A246167_pm = pm; A246167_cnt = cn; A246167_N = N;
    for (int i = 0; i < 64; i++) A246167_minpos[i] = 0;
    A246167_rec(1, 0);
    A246167_dfs(1, 0, 0);
    int k = 0;
    for (int i = 0; i < 64; i++)
        if (A246167_minpos[i]) A246167_res[k++] = A246167_minpos[i];
    for (int i = 1; i < k; i++) {
        uint64_t v = A246167_res[i];
        int j = i - 1;
        while (j >= 0 && A246167_res[j] > v) { A246167_res[j + 1] = A246167_res[j]; j--; }
        A246167_res[j + 1] = v;
    }
    A246167_nres = k;
    A246167_done_N = N;
    free(pr); free(pm);
}

seq_t a(idx_t n) {
    if (n < 1) return (seq_t)0;
    if (n > 60) return (seq_t)0;
    while ((idx_t)A246167_nres < n) {
        uint64_t N = A246167_done_N ? A246167_done_N * 2 : 1024;
        A246167_compute(N);
    }
    return (seq_t)A246167_res[n - 1];
}
