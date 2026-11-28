/*
 * A349095  Where ones occur in A349082. These correspond to rationals, 0 <
 *          p/q < 1, that have a unique solution, p/q = 1/x + 1/y, 0 < x < y.
 * https://oeis.org/A349095
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = index k of the n-th 1 in A349082; found by scanning the
 *            triangle of rationals x/y (rows y, x=1..y-1) and counting
 *            solutions of (a*p-b)(a*q-b)=b^2 with p<q, for reduced a/b
 * Range:     u8 n <= 105, u16 n <= 500, u32 n <= 500, u64 n <= 500,
 *            u128 n <= 500, big any n
 * Validated: full, pass, 500 terms through n = 500 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stddef.h>

static void A349095_rec(const uint64_t *pr, const int *ex, size_t i, size_t cnt,
                        uint64_t cur, uint64_t b, uint64_t a, unsigned *res) {
    if (i == cnt) {
        uint64_t d = cur;
        uint64_t e = (b * b) / d;
        if (d >= e) return;
        if ((d + b) % a != 0) return;
        if ((e + b) % a != 0) return;
        ++(*res);
        return;
    }
    uint64_t c = cur;
    for (int k = 0; k <= ex[i]; ++k) {
        A349095_rec(pr, ex, i + 1, cnt, c, b, a, res);
        c *= pr[i];
    }
}

static unsigned A349095_count(uint64_t x, uint64_t y) {
    uint64_t g = x, h = y;
    while (h) { uint64_t t = g % h; g = h; h = t; }
    uint64_t a = x / g, b = y / g;
    uint64_t pr[32];
    int ex[32];
    size_t cnt = 0;
    uint64_t n = b;
    for (uint64_t p = 2; p * p <= n; ++p) {
        if (n % p == 0) {
            int e = 0;
            while (n % p == 0) { n /= p; ++e; }
            pr[cnt] = p; ex[cnt] = 2 * e; ++cnt;
        }
    }
    if (n > 1) { pr[cnt] = n; ex[cnt] = 2; ++cnt; }
    unsigned res = 0;
    A349095_rec(pr, ex, 0, cnt, 1ULL, b, a, &res);
    return res;
}

static uint64_t *A349095_terms = NULL;
static size_t A349095_found = 0, A349095_cap = 0;
static uint64_t A349095_y = 2, A349095_x = 1, A349095_k = 1;

seq_t a(idx_t n) {
    if (n == 0) return 0;
    while (A349095_found < (size_t)n) {
        if (A349095_count(A349095_x, A349095_y) == 1) {
            if (A349095_found == A349095_cap) {
                A349095_cap = A349095_cap ? A349095_cap * 2 : 1024;
                A349095_terms = (uint64_t *)realloc(A349095_terms,
                                                    A349095_cap * sizeof(uint64_t));
            }
            A349095_terms[A349095_found++] = A349095_k;
        }
        ++A349095_k;
        ++A349095_x;
        if (A349095_x >= A349095_y) { ++A349095_y; A349095_x = 1; }
    }
    return (seq_t)A349095_terms[n - 1];
}
