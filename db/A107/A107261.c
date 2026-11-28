/*
 * A107261  Number of a(i), 0<=i<n, that are equal to A053615(n).
 * https://oeis.org/A107261
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = #{ i : 0 <= i < n, a(i) = A053615(n) }, where A053615(n)
 *            = |n - t*(t+1)|, t = floor(sqrt(n)); computed iteratively, a(0)
 *            = 0, keeping a running count of how often each value has
 *            occurred
 * Range:     u8 n <= 8532, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static uint64_t A107261_isqrt(uint64_t n)
{
    if (n == 0) return 0;
    uint64_t lo = 1, hi = n;
    if (hi > 4294967295ULL) hi = 4294967295ULL;
    while (lo <= hi) {
        uint64_t mid = lo + ((hi - lo) >> 1);
        if (mid <= n / mid) lo = mid + 1;
        else hi = mid - 1;
    }
    return hi;
}

static uint64_t A053615_a(uint64_t n)
{
    uint64_t t = A107261_isqrt(n);
    uint64_t c = t * (t + 1);
    return (n >= c) ? (n - c) : (c - n);
}

static uint64_t *A107261_terms = NULL;   /* terms a(0..computed-1) */
static uint64_t A107261_computed = 0;
static uint64_t A107261_terms_cap = 0;
static uint64_t *A107261_cnt = NULL;     /* cnt[v] = #{i < computed : a(i) = v} */
static uint64_t A107261_cnt_cap = 0;

static void A107261_ensure_cnt(uint64_t v)
{
    if (v < A107261_cnt_cap) return;
    uint64_t ncap = A107261_cnt_cap ? A107261_cnt_cap : 64;
    while (ncap <= v) ncap *= 2;
    A107261_cnt = (uint64_t *)realloc(A107261_cnt, ncap * sizeof(uint64_t));
    memset(A107261_cnt + A107261_cnt_cap, 0,
           (ncap - A107261_cnt_cap) * sizeof(uint64_t));
    A107261_cnt_cap = ncap;
}

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    if (N >= A107261_terms_cap) {
        uint64_t ncap = A107261_terms_cap ? A107261_terms_cap : 64;
        while (ncap <= N) ncap *= 2;
        A107261_terms = (uint64_t *)realloc(A107261_terms, ncap * sizeof(uint64_t));
        A107261_terms_cap = ncap;
    }
    while (A107261_computed <= N) {
        uint64_t k = A107261_computed;
        uint64_t target = A053615_a(k);
        A107261_ensure_cnt(target);
        uint64_t val = A107261_cnt[target];
        A107261_terms[k] = val;
        A107261_ensure_cnt(val);
        A107261_cnt[val]++;
        A107261_computed++;
    }
    return (seq_t)A107261_terms[N];
}
