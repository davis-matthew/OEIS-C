/*
 * A322492  Records in the number of ways to represent a number as truncated
 *          triangular number A008912.
 * https://oeis.org/A322492
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, more
 * Formula:   a(n) = n-th record of r(m) = number of pairs (N,k), 1<=k<=N,
 *            with C(N,2)+k*(N+1-k) = m. With M = 4m-1, r(m) = product of
 *            (e+1) over primes p = +-1 mod 12 in M (all other primes outside
 *            3 must have even exponent, and a + #(prime factors = 11 mod 12)
 *            must be odd, a = exponent of 3). Records come fr...
 * Range:     u8 n <= 19, u16 n <= 19, u32 n <= 19, u64 n <= 19, u128 n <= 19,
 *            big any n
 * Validated: partial, pass, 19 terms through n = 19 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>

typedef struct { uint64_t M; uint64_t g; } rec_cand_t;

static rec_cand_t *cand_arr = NULL;
static size_t cand_len = 0, cand_cap = 0;
static uint64_t *rec_arr = NULL;
static size_t rec_len = 0;
static uint64_t rec_bound = 0;

static uint64_t spl_pr[200];
static int spl_cl[200];
static int spl_np = 0;

static void spl_init(void) {
    if (spl_np) return;
    for (int p = 5; p < 2000; p++) {
        int r = p % 12;
        if (r != 1 && r != 11) continue;
        bool pr = true;
        for (int d = 2; d * d <= p; d++) if (p % d == 0) { pr = false; break; }
        if (!pr) continue;
        spl_pr[spl_np] = (uint64_t)p;
        spl_cl[spl_np] = (r == 11) ? 1 : 0;
        spl_np++;
    }
}

static void cand_add(uint64_t M, uint64_t g) {
    if (cand_len == cand_cap) {
        cand_cap = cand_cap ? cand_cap * 2 : 1024;
        cand_arr = (rec_cand_t *)realloc(cand_arr, cand_cap * sizeof(rec_cand_t));
    }
    cand_arr[cand_len].M = M;
    cand_arr[cand_len].g = g;
    cand_len++;
}

static void rec_dfs(int idx, uint64_t S, uint64_t g, int c, int cap0, int cap1, uint64_t B) {
    while (idx < spl_np && (spl_cl[idx] ? cap1 : cap0) == 0) idx++;
    if (idx >= spl_np || (cap0 == 0 && cap1 == 0)) {
        uint64_t M = (c & 1) ? S : 3 * S;
        if (M <= B) cand_add(M, g);
        return;
    }
    uint64_t p = spl_pr[idx];
    int k = spl_cl[idx];
    int cap = k ? cap1 : cap0;
    rec_dfs(idx + 1, S, g, c, k == 0 ? 0 : cap0, k == 1 ? 0 : cap1, B);
    uint64_t cur = S;
    for (int e = 1; e <= cap; e++) {
        if (cur > B / p) break;
        cur *= p;
        rec_dfs(idx + 1, cur, g * (uint64_t)(e + 1), c + (k ? e : 0),
                k == 0 ? e : cap0, k == 1 ? e : cap1, B);
    }
}

static int rec_cmp(const void *x, const void *y) {
    const rec_cand_t *a = (const rec_cand_t *)x;
    const rec_cand_t *b = (const rec_cand_t *)y;
    if (a->M < b->M) return -1;
    if (a->M > b->M) return 1;
    return 0;
}

static void rec_compute(uint64_t B) {
    spl_init();
    cand_len = 0;
    rec_dfs(0, 1, 1, 0, 64, 64, B);
    qsort(cand_arr, cand_len, sizeof(rec_cand_t), rec_cmp);
    free(rec_arr);
    rec_arr = (uint64_t *)malloc((cand_len + 1) * sizeof(uint64_t));
    rec_len = 0;
    uint64_t best = 0;
    for (size_t i = 0; i < cand_len; i++) {
        if (cand_arr[i].g > best) {
            best = cand_arr[i].g;
            rec_arr[rec_len++] = best;
        }
    }
}

seq_t a(idx_t n) {
    const uint64_t MAXB = 4000000000000000000ULL;
    if (n == 0) return 0;
    while ((uint64_t)rec_len < (uint64_t)n && rec_bound < MAXB) {
        if (rec_bound == 0) rec_bound = 1000000ULL;
        else if (rec_bound > MAXB / 1000) rec_bound = MAXB;
        else rec_bound *= 1000;
        rec_compute(rec_bound);
    }
    if ((uint64_t)rec_len >= (uint64_t)n) return (seq_t)rec_arr[n - 1];
    return 0;
}
