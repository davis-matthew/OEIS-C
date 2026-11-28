/*
 * A120000  Record values in A119999.
 * https://oeis.org/A120000
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   search: a(n) = n-th record value of A119999(m) over m =
 *            0,1,2,... A119999(m) = number of partitions of m into the
 *            distinct positive decimal substrings of m (coin-change DP). Most
 *            m are skipped quickly using upper bounds on the lattice-point
 *            count, computed in floating point: box bound (r+sum p)^j...
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 19, u64 n <= 33, u128 n <= 51,
 *            big any n
 * Validated: full, pass, 51 terms through n = 51 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static int A120000_get_parts(idx_t m, idx_t *parts) {
    unsigned rev[24], dig[24];
    int len = 0;
    idx_t t = m;
    while (t > 0) { rev[len++] = (unsigned)(t % 10); t /= 10; }
    for (int i = 0; i < len; ++i) dig[i] = rev[len - 1 - i];
    idx_t buf[256];
    int cnt = 0;
    for (int s = 0; s < len; ++s) {
        idx_t val = 0;
        for (int e = s; e < len; ++e) {
            val = val * 10 + dig[e];
            if (val == 0) continue;
            buf[cnt++] = val;
        }
    }
    for (int i = 1; i < cnt; ++i) {
        idx_t x = buf[i];
        int j = i;
        while (j > 0 && buf[j - 1] > x) { buf[j] = buf[j - 1]; --j; }
        buf[j] = x;
    }
    int k = 0;
    for (int i = 0; i < cnt; ++i)
        if (k == 0 || parts[k - 1] != buf[i]) parts[k++] = buf[i];
    return k;
}

/* bound on #{c >= 0 : sum c_i p_i <= r} for p[0..j-1]: (r+sum)^j * C */
static double A120000_box_coef(const idx_t *p, int j, double *sum_out) {
    double C = 1.0, s = 0.0;
    for (int i = 0; i < j; ++i) {
        C /= (double)(i + 1) * (double)p[i];
        s += (double)p[i];
    }
    *sum_out = s;
    return C;
}

static double A120000_powd(double x, int j) {
    double r = 1.0;
    for (int i = 0; i < j; ++i) r *= x;
    return r;
}

/* P sorted ascending (smallest part of S removed) */
static double A120000_bound0(idx_t m, const idx_t *P, int kp) {
    idx_t th = m / 32;
    int j = 0;
    while (j < kp && P[j] < th) ++j;
    double sum;
    double C = A120000_box_coef(P, j, &sum);
    double b = C * A120000_powd((double)m + sum, j);
    for (int i = j; i < kp; ++i) b *= (double)(m / P[i] + 1);
    return b;
}

static double *A120000_cnt = 0;
static size_t A120000_cnt_cap = 0;

static double A120000_bound1(idx_t m, const idx_t *P, int kp,
                             idx_t cells, idx_t mult) {
    idx_t g = m / cells;
    if (g < 1) g = 1;
    idx_t Gs = mult * g;
    int j = 0;
    while (j < kp && P[j] < Gs) ++j;
    double sum;
    double C = A120000_box_coef(P, j, &sum);
    idx_t T = m / g;
    if ((size_t)T + 1 > A120000_cnt_cap) {
        free(A120000_cnt);
        A120000_cnt_cap = (size_t)T + 1;
        A120000_cnt = (double *)malloc(A120000_cnt_cap * sizeof(double));
    }
    double *cnt = A120000_cnt;
    for (idx_t t = 0; t <= T; ++t) cnt[t] = 0.0;
    cnt[0] = 1.0;
    for (int i = j; i < kp; ++i) {
        idx_t q = P[i] / g;
        if (q > T) continue;
        for (idx_t t = q; t <= T; ++t) cnt[t] += cnt[t - q];
    }
    double total = 0.0;
    for (idx_t t = 0; t <= T; ++t)
        if (cnt[t] > 0.0)
            total += cnt[t] * C * A120000_powd((double)(m - g * t) + sum, j);
    return total;
}

static double *A120000_ddp = 0;
static size_t A120000_ddp_cap = 0;

static double A120000_count_double(idx_t m, const idx_t *parts, int k) {
    if ((size_t)m + 1 > A120000_ddp_cap) {
        free(A120000_ddp);
        A120000_ddp_cap = ((size_t)m + 1) * 2;
        A120000_ddp = (double *)malloc(A120000_ddp_cap * sizeof(double));
    }
    double *dp = A120000_ddp;
    for (idx_t s = 0; s <= m; ++s) dp[s] = 0.0;
    dp[0] = 1.0;
    for (int i = 0; i < k; ++i) {
        idx_t p = parts[i];
        if (p > m) continue;
        for (idx_t s = p; s <= m; ++s) dp[s] += dp[s - p];
    }
    return dp[m];
}

static seq_t A120000_exact(idx_t m) {
    idx_t parts[256];
    int k = (m == 0) ? 0 : A120000_get_parts(m, parts);
    seq_t *dp = mem_new(seq_t, (size_t)m + 1);
    dp[0] = 1;
    for (int i = 0; i < k; ++i) {
        idx_t p = parts[i];
        if (p > m) continue;
        for (idx_t s = p; s <= m; ++s) dp[s] += dp[s - p];
    }
    seq_t r = dp[m];
    mem_free(dp);
    return r;
}

static idx_t *A120000_rec_m = 0;
static size_t A120000_rec_cnt = 0, A120000_rec_cap = 0;
static seq_t *A120000_rec_val = 0;
static bool *A120000_rec_done = 0;
static idx_t A120000_scan = 1;
static double A120000_best_d = 1.0;
static idx_t A120000_best_m = 0;

static void A120000_push(idx_t m) {
    if (A120000_rec_cnt == A120000_rec_cap) {
        size_t nc = A120000_rec_cap ? A120000_rec_cap * 2 : 64;
        A120000_rec_m = (idx_t *)realloc(A120000_rec_m, nc * sizeof(idx_t));
        A120000_rec_done = (bool *)realloc(A120000_rec_done, nc * sizeof(bool));
        if (A120000_rec_val) A120000_rec_val = mem_resize(seq_t, A120000_rec_val, nc);
        else A120000_rec_val = mem_new(seq_t, nc);
        for (size_t i = A120000_rec_cap; i < nc; ++i) A120000_rec_done[i] = false;
        A120000_rec_cap = nc;
    }
    A120000_rec_m[A120000_rec_cnt++] = m;
}

static void A120000_scan_until(idx_t n) {
    idx_t parts[256];
    if (A120000_rec_cnt == 0) A120000_push(0);   /* A119999(0) = 1 */
    while ((idx_t)A120000_rec_cnt < n) {
        idx_t m = A120000_scan++;
        int k = A120000_get_parts(m, parts);
        double thr = A120000_best_d * (1.0 - 1e-6);
        if (m >= 1024 && k >= 1) {
            if (A120000_bound0(m, parts + 1, k - 1) < thr) continue;
            if (A120000_bound1(m, parts + 1, k - 1, 256, 8) < thr) continue;
            if (A120000_bound1(m, parts + 1, k - 1, 4096, 32) < thr) continue;
        }
        double v = A120000_count_double(m, parts, k);
        if (v < thr) continue;
        bool rec;
        if (v > A120000_best_d * (1.0 + 1e-6)) rec = true;
        else {
            seq_t e1 = A120000_exact(m);
            seq_t e0 = A120000_exact(A120000_best_m);
            rec = e1 > e0;
        }
        if (rec) {
            A120000_push(m);
            if (v > A120000_best_d) A120000_best_d = v;
            A120000_best_m = m;
        }
    }
}

seq_t a(idx_t n) {
    if (n < 1) return 0;
    A120000_scan_until(n);
    size_t i = (size_t)(n - 1);
    if (!A120000_rec_done[i]) {
        A120000_rec_val[i] = A120000_exact(A120000_rec_m[i]);
        A120000_rec_done[i] = true;
    }
    return A120000_rec_val[i];
}
