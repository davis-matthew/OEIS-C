/*
 * A276488  Numbers k that divide A003714(k).
 * https://oeis.org/A276488
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search for all k with A003714(k) = q*k. For each top Zeckendorf
 *            position t and each possible quotient q, a branch-and-bound DFS
 *            over the remaining Zeckendorf digits finds every k with sum_i
 *            d_i*(2^i - q*F(i+2)) = 0 (no two adjacent d_i = 1). The results
 *            are sorted to give the terms in increasing...
 * Range:     u8 n <= 5, u16 n <= 13, u32 n <= 35, u64 n <= 35, u128 n <= 35,
 *            big any n
 * Validated: partial, pass, 35 terms through n = 35 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>

#define A276488_TMAX 58
#define A276488_CAP 4096

static uint64_t A276488_W[64];
static int64_t A276488_C[64], A276488_PS[64], A276488_NS[64];
static uint64_t A276488_res[A276488_CAP];
static int A276488_cnt = 0;

static void A276488_dfs(int j, int64_t S, uint64_t k) {
    if (j < 0) {
        if (S == 0 && A276488_cnt < A276488_CAP) A276488_res[A276488_cnt++] = k;
        return;
    }
    if (S + A276488_NS[j] > 0 || S + A276488_PS[j] < 0) return;
    A276488_dfs(j - 1, S, k);
    A276488_dfs(j - 2, S + A276488_C[j], k + A276488_W[j]);
}

static int A276488_cmp(const void *x, const void *y) {
    uint64_t p = *(const uint64_t *)x, q = *(const uint64_t *)y;
    return (p > q) - (p < q);
}

seq_t a(idx_t n) {
    static int init = 0;
    static int tdone = -1;
    int i;
    if (!init) {
        A276488_W[0] = 1;
        A276488_W[1] = 2;
        for (i = 2; i < 64; i++) A276488_W[i] = A276488_W[i - 1] + A276488_W[i - 2];
        init = 1;
    }
    if (n < 1) return 0;
    while ((idx_t)A276488_cnt < n && tdone < A276488_TMAX) {
        int t = tdone + 1;
        int start = A276488_cnt;
        uint64_t p2 = (uint64_t)1 << t;
        uint64_t qlo = p2 / A276488_W[t + 1];
        uint64_t qhi = (p2 / 3 * 4 + 4) / A276488_W[t] + 1;
        uint64_t q;
        if (qlo < 1) qlo = 1;
        for (q = qlo; q <= qhi; q++) {
            int64_t ps = 0, ns = 0;
            for (i = 0; i < t; i++) {
                int64_t c = (int64_t)((uint64_t)1 << i) - (int64_t)(q * A276488_W[i]);
                A276488_C[i] = c;
                if (c > 0) ps += c; else ns += c;
                A276488_PS[i] = ps;
                A276488_NS[i] = ns;
            }
            A276488_dfs(t - 2, (int64_t)p2 - (int64_t)(q * A276488_W[t]), A276488_W[t]);
        }
        if (A276488_cnt - start > 1)
            qsort(A276488_res + start, (size_t)(A276488_cnt - start), sizeof(uint64_t), A276488_cmp);
        tdone = t;
    }
    if (n > (idx_t)A276488_cnt) return 0;
    return (seq_t)A276488_res[n - 1];
}
