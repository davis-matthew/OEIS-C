/*
 * A360129  Numbers k such that A360119(k) > 1, but which have no divisors d >
 *          1 such that d+1 is also a divisor.
 * https://oeis.org/A360129
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k with A088722(k) = 0 and A360119(k) > 1; found by
 *            incremental search with memoization
 * Range:     u8 none, u16 n <= 47, u32 n <= 47, u64 n <= 47, u128 n <= 47,
 *            big any n
 * Validated: partial, pass, 47 terms through n = 47 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

static int A360129_cmp(const void *p1, const void *p2)
{
    idx_t x = *(const idx_t *)p1, y = *(const idx_t *)p2;
    return (x > y) - (x < y);
}

static bool A360129_find(const idx_t *arr, size_t n, idx_t val)
{
    size_t lo = 0, hi = n;
    while (lo < hi) {
        size_t mid = (lo + hi) >> 1;
        if (arr[mid] == val) return true;
        if (arr[mid] < val) lo = mid + 1; else hi = mid;
    }
    return false;
}

static idx_t A360129_divs[16384];
static idx_t A360129_diffs[16384];

/* true if k qualifies */
static bool A360129_test(idx_t k)
{
    size_t len = 0, i;
    size_t low = 0;
    idx_t d;
    if (k < 2) return false;
    for (d = 1; d <= k / d; ++d) {
        if (k % d == 0) {
            A360129_divs[len++] = d;
            low++;
        }
    }
    /* append upper divisors in ascending order */
    {
        size_t j = low;
        while (j > 0) {
            --j;
            idx_t u = k / A360129_divs[j];
            if (u != A360129_divs[j]) A360129_divs[len++] = u;
        }
    }
    /* A088722 == 0 check: no consecutive divisors d, d+1 with d>1 */
    for (i = 1; i + 1 < len; ++i)
        if (A360129_divs[i + 1] == A360129_divs[i] + 1) return false;
    if (len < 2) return false;

    size_t dlen = len - 1;
    for (i = 0; i < dlen; ++i)
        A360129_diffs[i] = A360129_divs[i + 1] - A360129_divs[i];
    qsort(A360129_diffs, dlen, sizeof(idx_t), A360129_cmp);

    long long a = 0, b = 0;
    for (i = 0; i < len; ++i)
        if (!A360129_find(A360129_diffs, dlen, A360129_divs[i])) ++a;
    for (i = 0; i < dlen; ++i)
        if (!A360129_find(A360129_divs, len, A360129_diffs[i])) ++b;
    return (a - b) > 1;
}

static idx_t *A360129_terms = 0;
static size_t A360129_cnt = 0, A360129_cap = 0;
static idx_t A360129_next = 1;

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    while (A360129_cnt < (size_t)n) {
        if (A360129_test(A360129_next)) {
            if (A360129_cnt == A360129_cap) {
                size_t nc = A360129_cap ? A360129_cap * 2 : 256;
                idx_t *t = (idx_t *)realloc(A360129_terms, nc * sizeof(idx_t));
                if (!t) return (seq_t)0;
                A360129_terms = t;
                A360129_cap = nc;
            }
            A360129_terms[A360129_cnt++] = A360129_next;
        }
        ++A360129_next;
    }
    return (seq_t)A360129_terms[n - 1];
}
