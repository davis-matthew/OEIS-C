/*
 * A327523  Number of factorizations of the n-th number with distinct prime
 *          multiplicities A130091(n) into numbers > 1 with distinct prime
 *          multiplicities.
 * https://oeis.org/A327523
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = number of multiset factorizations of m = A130091(n) into
 *            factors > 1, each having distinct prime multiplicities (computed
 *            by search over divisors)
 * Range:     u8 n <= 85, u16 n <= 85, u32 n <= 85, u64 n <= 85, u128 n <= 85,
 *            big any n
 * Validated: partial, pass, 85 terms through n = 85 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

static bool A327523_special(uint64_t v)
{
    bool used[70];
    for (int i = 0; i < 70; i++) used[i] = false;
    if (v == 0) return false;
    for (uint64_t p = 2; p * p <= v; p++) {
        if (v % p == 0) {
            int e = 0;
            while (v % p == 0) { v /= p; e++; }
            if (e >= 70 || used[e]) return false;
            used[e] = true;
        }
    }
    if (v > 1) {
        if (used[1]) return false;
    }
    return true;
}

static uint64_t *A327523_terms = NULL;
static size_t A327523_len = 0, A327523_cap = 0;
static uint64_t A327523_next = 1;

static uint64_t A327523_nth(uint64_t n)
{
    while (A327523_len < n) {
        if (A327523_special(A327523_next)) {
            if (A327523_len >= A327523_cap) {
                A327523_cap = A327523_cap ? A327523_cap * 2 : 64;
                A327523_terms = (uint64_t *)realloc(A327523_terms, A327523_cap * sizeof(uint64_t));
                if (!A327523_terms) exit(1);
            }
            A327523_terms[A327523_len++] = A327523_next;
        }
        A327523_next++;
    }
    return A327523_terms[n - 1];
}

static int A327523_cmp(const void *x, const void *y)
{
    uint64_t a1 = *(const uint64_t *)x, b1 = *(const uint64_t *)y;
    return a1 < b1 ? -1 : (a1 > b1 ? 1 : 0);
}

static uint64_t *A327523_ds = NULL;
static size_t A327523_nd = 0;

static uint64_t A327523_rec(uint64_t rem, size_t start)
{
    if (rem == 1) return 1;
    uint64_t total = 0;
    for (size_t j = start; j < A327523_nd; j++) {
        uint64_t d = A327523_ds[j];
        if (d > rem) break;
        if (rem % d == 0) total += A327523_rec(rem / d, j);
    }
    return total;
}

seq_t a(idx_t n)
{
    uint64_t m = A327523_nth((uint64_t)n);
    if (m == 1) return (seq_t)1;
    size_t cap = 64;
    uint64_t *tmp = (uint64_t *)malloc(cap * sizeof(uint64_t));
    if (!tmp) exit(1);
    size_t cnt = 0;
    for (uint64_t d = 1; d * d <= m; d++) {
        if (m % d == 0) {
            uint64_t cands[2];
            int nc = 0;
            cands[nc++] = d;
            if (d * d != m) cands[nc++] = m / d;
            for (int k = 0; k < nc; k++) {
                if (cands[k] > 1 && A327523_special(cands[k])) {
                    if (cnt >= cap) {
                        cap *= 2;
                        tmp = (uint64_t *)realloc(tmp, cap * sizeof(uint64_t));
                        if (!tmp) exit(1);
                    }
                    tmp[cnt++] = cands[k];
                }
            }
        }
    }
    qsort(tmp, cnt, sizeof(uint64_t), A327523_cmp);
    A327523_ds = tmp;
    A327523_nd = cnt;
    uint64_t r = A327523_rec(m, 0);
    free(tmp);
    A327523_ds = NULL;
    A327523_nd = 0;
    return (seq_t)r;
}
