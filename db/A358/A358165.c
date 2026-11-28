/*
 * A358165  Irregular triangular array read by rows. T(n,k) is the number of
 *          direct sum decompositions V_1 + V_2 + ... + V_m = GF(2)^n with the
 *          dimensions of the V_i corresponding to the k-th partition of n in
 *          canonical ordering, n >= 0, 1 <= k <= A000041(n).
 * https://oeis.org/A358165
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   T(n,k) = A002884(n)/Product_{j=1..n} (A002884(j)^a_j * a_j!),
 *            where a_j is the number of parts of size j in the k-th partition
 *            of n (partitions in reverse lexicographic order, largest part
 *            first); a(m) is the m-th entry of the triangle read by rows. The
 *            code computes it as a product of 2^(d*(m-d)...
 * Range:     u8 n <= 8, u16 n <= 15, u32 n <= 35, u64 n <= 44, u128 n <= 44,
 *            big any n
 * Validated: partial, pass, 45 terms through n = 44 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include "../utils/mem.h"

#define A358165_MAXR 1000

static unsigned long long a358165_p[A358165_MAXR + 1];
static int a358165_pinit = 0;

static void a358165_init_p(void)
{
    int i, j;
    if (a358165_pinit) return;
    for (i = 0; i <= A358165_MAXR; i++) a358165_p[i] = 0;
    a358165_p[0] = 1;
    for (j = 1; j <= A358165_MAXR; j++)
        for (i = j; i <= A358165_MAXR; i++)
            a358165_p[i] += a358165_p[i - j];
    a358165_pinit = 1;
}

seq_t a(idx_t n)
{
    int r, i, t;
    unsigned long long idx, k;
    a358165_init_p();
    idx = (unsigned long long)n;
    r = 0;
    while (r < A358165_MAXR && idx >= a358165_p[r]) {
        idx -= a358165_p[r];
        r++;
    }
    k = idx;

    /* k-th partition of r in reverse lexicographic order */
    int *parts = (int *)mem_new(int, (size_t)r + 2);
    int cnt;
    if (r == 0) {
        cnt = 0;
    } else {
        cnt = 1;
        parts[0] = r;
        unsigned long long s;
        for (s = 0; s < k; s++) {
            int rem = 0;
            while (cnt > 0 && parts[cnt - 1] == 1) { rem++; cnt--; }
            int v = parts[cnt - 1] - 1;
            parts[cnt - 1] = v;
            rem++;
            while (rem > 0) {
                int x = rem < v ? rem : v;
                parts[cnt++] = x;
                rem -= x;
            }
        }
    }

    /* q-binomials at q = 2: qb[m][d] = qb[m-1][d-1] + 2^d qb[m-1][d] */
    size_t W = (size_t)r + 1;
    seq_t *qb = mem_new(seq_t, W * W);
    int m, d;
    for (m = 0; m <= r; m++) {
        qb[(size_t)m * W] = 1;
        for (d = 1; d <= m; d++) {
            seq_t t1 = (d <= m - 1) ? qb[(size_t)(m - 1) * W + d] : (seq_t)0;
            for (t = 0; t < d; t++) t1 = t1 + t1;
            qb[(size_t)m * W + d] = qb[(size_t)(m - 1) * W + (d - 1)] + t1;
        }
    }

    seq_t res = 1;
    int rest = r;
    int prev = -1, run = 0;
    for (i = 0; i < cnt; i++) {
        int p = parts[i];
        if (p != prev) { prev = p; run = 0; }
        run++;
        seq_t g = qb[(size_t)rest * W + p];
        long long sh = (long long)p * (rest - p);
        long long z;
        for (z = 0; z < sh; z++) g = g + g;
        res = res * g;
        res = res / (seq_t)run;
        rest -= p;
    }
    mem_free(qb);
    mem_free(parts);
    return res;
}
