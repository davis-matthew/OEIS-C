/*
 * A195101  Solid numbers. Numbers m such that A005245(m) < A005245(k) +
 *          A005245(m-k) for 1<= k < m.
 * https://oeis.org/A195101
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m with A005245(m) < A005245(k)+A005245(m-k) for
 *            1<=k<m; computed by incremental search, using only solid k for
 *            the sums
 * Range:     u8 n <= 155, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stddef.h>

static int *sol_c = NULL;       /* complexity table */
static idx_t sol_cap = 0;
static idx_t sol_done = 0;      /* c[1..done] computed */
static idx_t *sol_list = NULL;  /* solid numbers in order */
static idx_t sol_cnt = 0;
static idx_t sol_lcap = 0;

seq_t a(idx_t n) {
    if (n < 1) return (seq_t)0;
    while (sol_cnt < n) {
        idx_t m = sol_done + 1;
        if (m + 1 > sol_cap) {
            idx_t nc = sol_cap ? sol_cap * 2 : 1024;
            int *nt = (int *)realloc(sol_c, (size_t)nc * sizeof(int));
            if (!nt) return (seq_t)0;
            sol_c = nt;
            sol_cap = nc;
        }
        if (sol_cnt + 1 > sol_lcap) {
            idx_t nc = sol_lcap ? sol_lcap * 2 : 1024;
            idx_t *nl = (idx_t *)realloc(sol_list, (size_t)nc * sizeof(idx_t));
            if (!nl) return (seq_t)0;
            sol_list = nl;
            sol_lcap = nc;
        }
        if (m == 1) {
            sol_c[0] = 0;
            sol_c[1] = 1;
            sol_list[sol_cnt++] = 1;
            sol_done = 1;
            continue;
        }
        int s = 1 << 30, p = 1 << 30;
        for (idx_t i = 0; i < sol_cnt; i++) {
            idx_t k = sol_list[i];
            if (k > m / 2) break;
            int c = sol_c[k] + sol_c[m - k];
            if (c < s) s = c;
        }
        for (idx_t d = 2; d * d <= m; d++) {
            if (m % d == 0) {
                int c = sol_c[d] + sol_c[m / d];
                if (c < p) p = c;
            }
        }
        sol_c[m] = p < s ? p : s;
        if (p < s) sol_list[sol_cnt++] = m;
        sol_done = m;
    }
    return (seq_t)sol_list[n - 1];
}
