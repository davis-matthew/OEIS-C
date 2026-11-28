/*
 * A343147  The number of partitions of the n-th primorial into distinct
 *          parts.
 * https://oeis.org/A343147
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A000009(A002110(n)); A000009 via Euler pentagonal
 *            recurrence: p(0)=1, p(m) = Sum_{k>=1} (-1)^(k+1)
 *            (p(m-k(3k-1)/2)+p(m-k(3k+1)/2)) for the partition-function Q,
 *            with the distinct-parts count computed as Q(m) = e(m) +
 *            Sum_{k>=1} (-1)^(k+1)(Q(m-k(3k-1)/2)+Q(m-k(3k+1)/2))
 * Range:     u8 n <= 2, u16 n <= 3, u32 n <= 4, u64 n <= 4, u128 n <= 5,
 *            big any n
 * Validated: full, pass, 7 terms through n = 6 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include "../utils/mem.h"

static seq_t *pr_tab = NULL;
static idx_t pr_size = 0; /* number of valid entries */

static int pr_e2(idx_t n)
{
    idx_t m, j;
    if (n & 1) return 0;
    m = n / 2;
    for (j = 0;; j++) {
        idx_t g1 = j * (3 * j - (j > 0 ? 1 : 0)) / 2;
        idx_t g2 = j * (3 * j + 1) / 2;
        if (g1 > m) break;
        if (g1 == m || g2 == m) return (j & 1) ? -1 : 1;
    }
    return 0;
}

static idx_t pr_primorial(idx_t n)
{
    idx_t r = 1, c = 2, cnt = 0;
    while (cnt < n) {
        int isp = 1;
        idx_t d;
        for (d = 2; d * d <= c; d++)
            if (c % d == 0) { isp = 0; break; }
        if (isp) { r *= c; cnt++; }
        c++;
    }
    return r;
}

seq_t a(idx_t n)
{
    idx_t N = pr_primorial(n);
    if (N + 1 > pr_size) {
        idx_t i;
        if (pr_tab) mem_free(pr_tab);
        pr_tab = mem_new(seq_t, N + 1);
        for (i = 0; i <= N; i++) {
            seq_t pos = 0, neg = 0;
            idx_t k;
            int e = pr_e2(i);
            if (e > 0) pos += 1;
            else if (e < 0) neg += 1;
            for (k = 1;; k++) {
                idx_t g1 = k * (3 * k - 1) / 2;
                idx_t g2 = k * (3 * k + 1) / 2;
                if (g1 > i) break;
                if (k & 1) {
                    pos += pr_tab[i - g1];
                    if (g2 <= i) pos += pr_tab[i - g2];
                } else {
                    neg += pr_tab[i - g1];
                    if (g2 <= i) neg += pr_tab[i - g2];
                }
            }
            pr_tab[i] = pos - neg;
        }
        pr_size = N + 1;
    }
    return pr_tab[N];
}
