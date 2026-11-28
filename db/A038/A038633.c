/*
 * A038633  Numbers k such that k-th and (k+1)-st term of A038593 differ by 2.
 * https://oeis.org/A038633
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = k-th index with A038593(k+1) - A038593(k) = 2, where
 *            A038593 = differences of positive cubes (a^3-b^3, a>b>0) with 1,
 *            2 or 3 representations; computed by enumerating all cube
 *            differences up to a doubling bound D, sorting, counting
 *            multiplicities
 * Range:     u8 none, u16 n <= 22, u32 n <= 500, u64 n <= 500, u128 n <= 500,
 *            big any n
 * Validated: full, pass, 500 terms through n = 500 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

static int A038633_cmp(const void *p, const void *q)
{
    const seq_t *x = (const seq_t *)p;
    const seq_t *y = (const seq_t *)q;
    if (*x < *y) return -1;
    if (*x > *y) return 1;
    return 0;
}

/* enumerate all a^3-b^3 <= D (a>b>=1); write into out if non-NULL; return count */
static size_t A038633_enum(seq_t D, seq_t *out)
{
    size_t cnt = 0;
    for (seq_t a = 2;; ++a) {
        seq_t a3 = a * a * a;
        seq_t p3 = (a - 1) * (a - 1) * (a - 1);
        if (a3 - p3 > D) break;
        for (seq_t b = a - 1; b >= 1; --b) {
            seq_t d = a3 - b * b * b;
            if (d > D) break;
            if (out) out[cnt] = d;
            ++cnt;
        }
    }
    return cnt;
}

static seq_t *A038633_ks = NULL;
static size_t A038633_nk = 0;
static seq_t A038633_D = 0;
static bool A038633_done = false;  /* cannot grow further */

static void A038633_build(seq_t D)
{
    size_t total = A038633_enum(D, NULL);
    seq_t *diffs = mem_new(seq_t, total + 1);
    A038633_enum(D, diffs);
    mem_qsort(diffs, total, sizeof(seq_t), A038633_cmp);

    seq_t *vals = mem_new(seq_t, total + 1);
    size_t m = 0;
    for (size_t i = 0; i < total;) {
        size_t j = i + 1;
        while (j < total && diffs[j] == diffs[i]) ++j;
        if (j - i <= 3) vals[m++] = diffs[i];
        i = j;
    }
    mem_free(diffs);

    seq_t *ks = mem_new(seq_t, m + 1);
    size_t nk = 0;
    for (size_t i = 0; i + 1 < m; ++i) {
        if (vals[i + 1] - vals[i] == 2) ks[nk++] = (seq_t)(i + 1);
    }
    mem_free(vals);
    if (A038633_ks) mem_free(A038633_ks);
    A038633_ks = ks;
    A038633_nk = nk;
    A038633_D = D;
}

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    if (A038633_D == 0) A038633_build((seq_t)1024);
    while (A038633_nk < (size_t)n && !A038633_done) {
        seq_t nd = A038633_D * 2;
        if (nd <= A038633_D) { A038633_done = true; break; }
        A038633_build(nd);
    }
    if (A038633_nk < (size_t)n) return 0;
    return A038633_ks[n - 1];
}
