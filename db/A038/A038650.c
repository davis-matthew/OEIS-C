/*
 * A038650  Gaps of 5 in sequence A038593 (upper terms).
 * https://oeis.org/A038650
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th term b of A038593 such that b-5 is also in A038593
 *            and is its predecessor (adjacent terms differing by 5); computed
 *            by sieve over cube differences with growing bound
 * Range:     u8 n <= 1, u16 n <= 3, u32 n <= 31, u64 n <= 31, u128 n <= 31,
 *            big any n
 * Validated: partial, pass, 31 terms through n = 31 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

static unsigned long long *A038650_res = NULL;
static size_t A038650_cnt = 0;
static bool A038650_init = false;

static int A038650_cmp(const void *x, const void *y)
{
    unsigned long long p = *(const unsigned long long *)x;
    unsigned long long q = *(const unsigned long long *)y;
    return (p < q) ? -1 : (p > q);
}

static void A038650_build(unsigned long long V)
{
    size_t total = 0;
    for (unsigned long long b = 1;; b++) {
        unsigned long long b3 = b * b * b;
        if ((b + 1) * (b + 1) * (b + 1) - b3 > V) break;
        for (unsigned long long a = b + 1; a * a * a - b3 <= V; a++) total++;
    }
    unsigned long long *d = (unsigned long long *)malloc((total + 1) * sizeof(unsigned long long));
    size_t k = 0;
    for (unsigned long long b = 1;; b++) {
        unsigned long long b3 = b * b * b;
        if ((b + 1) * (b + 1) * (b + 1) - b3 > V) break;
        for (unsigned long long a = b + 1; a * a * a - b3 <= V; a++) d[k++] = a * a * a - b3;
    }
    qsort(d, total, sizeof(unsigned long long), A038650_cmp);
    /* filter values with <=3 representations */
    size_t m = 0;
    for (size_t i = 0; i < total;) {
        size_t j = i + 1;
        while (j < total && d[j] == d[i]) j++;
        if (j - i <= 3) d[m++] = d[i];
        i = j;
    }
    free(A038650_res);
    A038650_res = (unsigned long long *)malloc((m + 1) * sizeof(unsigned long long));
    size_t r = 0;
    for (size_t i = 1; i < m; i++)
        if (d[i] - d[i - 1] == 5) A038650_res[r++] = d[i];
    A038650_cnt = r;
    free(d);
}

seq_t a(idx_t n)
{
    static unsigned long long V = 0;
    if (n < 1) return 0;
    if (!A038650_init) {
        V = 1ULL << 24;
        A038650_build(V);
        A038650_init = true;
    }
    while (A038650_cnt < (size_t)n) {
        if (V >= (1ULL << 40)) return 0;
        V <<= 2;
        A038650_build(V);
    }
    return (seq_t)A038650_res[n - 1];
}
