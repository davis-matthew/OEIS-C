/*
 * A119396  Numbers n such that A086793(n)=20.
 * https://oeis.org/A119396
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  base, nonn
 * Formula:   a(n) = n-th m such that A086793(m)=20, where A086793(m) counts
 *            iterations of x -> sum of digit sums of all divisors of x needed
 *            to reach 1 or 15; found by a sieve search with memoization
 * Range:     u8 none, u16 n <= 1411, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static uint64_t *A119396_terms = 0;
static size_t A119396_cnt = 0;
static uint64_t A119396_limit = 0;

static uint64_t A119396_ds(uint64_t x) {
    uint64_t s = 0;
    while (x) { s += x % 10; x /= 10; }
    return s;
}

static uint64_t A119396_direct(uint64_t n) {
    uint64_t s = 0;
    for (uint64_t i = 1; i <= n / i; ++i) {
        if (n % i == 0) {
            s += A119396_ds(i);
            uint64_t d = n / i;
            if (d != i) s += A119396_ds(d);
        }
    }
    return s;
}

static void A119396_build(uint64_t L) {
    uint64_t *f = (uint64_t *)calloc((size_t)L + 1, sizeof(uint64_t));
    unsigned char *memo = (unsigned char *)malloc((size_t)L + 1);
    size_t cap = 1024, cnt = 0;
    uint64_t *terms = (uint64_t *)malloc(cap * sizeof(uint64_t));
    uint64_t d, k, m;
    memset(memo, 255, (size_t)L + 1);
    for (d = 1; d <= L; ++d) {
        uint64_t s = A119396_ds(d);
        for (k = d; k <= L; k += d) f[k] += s;
    }
    memo[1] = 0;
    memo[15] = 0;
    for (m = 1; m <= L; ++m) {
        uint64_t path[2000];
        int len = 0;
        uint64_t cur = m;
        unsigned base = 0;
        int i;
        for (;;) {
            if (cur == 1 || cur == 15) { base = 0; break; }
            if (cur <= L && memo[cur] != 255) { base = memo[cur]; break; }
            if (len >= 1999) { base = 0; break; }
            path[len++] = cur;
            cur = (cur <= L) ? f[cur] : A119396_direct(cur);
        }
        for (i = len - 1; i >= 0; --i) {
            base++;
            if (path[i] <= L) memo[path[i]] = (unsigned char)(base > 254 ? 254 : base);
        }
        if (memo[m] == 20) {
            if (cnt == cap) {
                cap *= 2;
                terms = (uint64_t *)realloc(terms, cap * sizeof(uint64_t));
            }
            terms[cnt++] = m;
        }
    }
    free(f);
    free(memo);
    free(A119396_terms);
    A119396_terms = terms;
    A119396_cnt = cnt;
    A119396_limit = L;
}

seq_t a(idx_t n) {
    uint64_t L = A119396_limit ? A119396_limit : (1u << 16);
    while (A119396_limit == 0 || A119396_cnt < (size_t)n) {
        if (A119396_limit != 0) L = A119396_limit * 2;
        A119396_build(L);
    }
    return (seq_t)A119396_terms[n - 1];
}
