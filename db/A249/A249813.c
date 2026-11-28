/*
 * A249813  Permutation of natural numbers: a(1) = 1, a(n) =
 *          A000079(A055396(n+1)-1) * ((2 * a(A078898(n+1))) - 1).
 * https://oeis.org/A249813
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1) = 1, a(n) = 2^(A055396(n+1)-1) * (2*a(A078898(n+1)) - 1)
 * Range:     u8 n <= 21, u16 n <= 57, u32 n <= 135, u64 n <= 311,
 *            u128 n <= 725, big any n
 * Validated: full, pass, 1024 terms through n = 1024 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static idx_t *a249813_pidx = NULL; /* A055396(m) */
static idx_t *a249813_rank = NULL; /* A078898(m) */
static idx_t a249813_lim = 0;

static void a249813_build(idx_t N)
{
    idx_t m, p;
    idx_t *spf, *cnt;
    idx_t pc = 0;
    free(a249813_pidx);
    free(a249813_rank);
    spf = (idx_t *)malloc((size_t)(N + 1) * sizeof(idx_t));
    cnt = (idx_t *)malloc((size_t)(N + 1) * sizeof(idx_t));
    a249813_pidx = (idx_t *)malloc((size_t)(N + 1) * sizeof(idx_t));
    a249813_rank = (idx_t *)malloc((size_t)(N + 1) * sizeof(idx_t));
    for (m = 0; m <= N; m++) {
        spf[m] = 0;
        cnt[m] = 0;
        a249813_pidx[m] = 0;
        a249813_rank[m] = 0;
    }
    for (m = 2; m <= N; m++) {
        if (spf[m] == 0) {
            spf[m] = m;
            pc++;
            a249813_pidx[m] = pc;
            if (m <= N / m)
                for (p = m * m; p <= N; p += m)
                    if (spf[p] == 0)
                        spf[p] = m;
        }
    }
    a249813_rank[1] = 1;
    for (m = 2; m <= N; m++) {
        p = spf[m];
        cnt[p]++;
        a249813_rank[m] = cnt[p];
        a249813_pidx[m] = a249813_pidx[p];
    }
    free(spf);
    free(cnt);
    a249813_lim = N;
}

static seq_t a249813_rec(idx_t n)
{
    idx_t m, i, r, k;
    seq_t v;
    if (n <= 1)
        return (seq_t)1;
    m = n + 1;
    i = a249813_pidx[m];
    r = a249813_rank[m];
    v = a249813_rec(r);
    v = (seq_t)2 * v - (seq_t)1;
    for (k = 1; k < i; k++)
        v = v * (seq_t)2;
    return v;
}

seq_t a(idx_t n)
{
    if (n <= 1)
        return (seq_t)1;
    if (n + 1 > a249813_lim) {
        idx_t N = n + 1;
        if (N < 2 * a249813_lim)
            N = 2 * a249813_lim;
        if (N < 64)
            N = 64;
        a249813_build(N);
    }
    return a249813_rec(n);
}
