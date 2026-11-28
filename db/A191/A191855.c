/*
 * A191855  Second factor in happy factorization of n-th rectangular number.
 * https://oeis.org/A191855
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A007967(A007969(n)), where A007969(n) is the n-th
 *            rectangular number (search), and A007967(m) is the second factor
 *            in the happy factorization of m (via continued fraction of
 *            sqrt(m))
 * Range:     u8 n <= 163, u16 n <= 200, u32 n <= 200, u64 n <= 200,
 *            u128 n <= 200, big any n
 * Validated: full, pass, 200 terms through n = 200 (2026-11-26)
 * Helpers:   gcd_u64, isqrt_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include "../utils/gcd_u64.h"
#include "../utils/isqrt_u64.h"

static uint64_t rect_isqrt(uint64_t x) {
    uint64_t r = 0;
    while ((r + 1) * (r + 1) <= x) r++;
    return r;
}

static bool rect_is_rect(uint64_t m) {
    uint64_t a0 = rect_isqrt(m);
    if (a0 * a0 == m) return false;
    uint64_t mk = 0, dk = 1, ak = a0, L = 0;
    while (ak != 2 * a0) {
        mk = dk * ak - mk;
        dk = (m - mk * mk) / dk;
        ak = (a0 + mk) / dk;
        L++;
    }
    uint64_t N = (L % 2 == 0) ? L - 1 : 2 * L - 1;
    unsigned p1 = 1, p2 = 0, q1 = 0, q2 = 1;
    mk = 0; dk = 1; ak = a0;
    for (uint64_t k = 0;; k++) {
        unsigned am = (unsigned)(ak & 1);
        unsigned p = (am * p1 + p2) & 1;
        unsigned q = (am * q1 + q2) & 1;
        p2 = p1; p1 = p;
        q2 = q1; q1 = q;
        if (k == N) break;
        mk = dk * ak - mk;
        dk = (m - mk * mk) / dk;
        ak = (a0 + mk) / dk;
    }
    return p1 == 1 && q1 == 0;
}

static uint64_t *rect_terms = NULL;
static uint64_t rect_nterms = 0, rect_cap = 0;
static uint64_t rect_next_m = 2;

static uint64_t A007969_a(uint64_t n) {
    while (rect_nterms < n) {
        if (rect_is_rect(rect_next_m)) {
            if (rect_nterms == rect_cap) {
                rect_cap = rect_cap ? rect_cap * 2 : 1024;
                rect_terms = (uint64_t *)realloc(rect_terms, (size_t)rect_cap * sizeof(uint64_t));
            }
            rect_terms[rect_nterms++] = rect_next_m;
        }
        rect_next_m++;
    }
    return rect_terms[n - 1];
}

static uint64_t A007967_a(uint64_t N) {
    uint64_t r = isqrt_u64(N);
    if (r * r == N) return r;

    uint64_t M = 2 * N;
    uint64_t a0 = r;
    uint64_t m = 0, d = 1, ai = a0;
    uint64_t hm1 = 1, hm2 = 0;
    uint64_t km1 = 0, km2 = 1;
    uint64_t h = 0, k = 0;
    uint64_t i = 0;
    for (;;) {
        h = ((ai % M) * hm1 + hm2) % M;
        k = ((ai % M) * km1 + km2) % M;
        hm2 = hm1; hm1 = h;
        km2 = km1; km1 = k;
        m = d * ai - m;
        d = (N - m * m) / d;
        ai = (a0 + m) / d;
        if (ai == 2 * a0 && ((i + 1) % 2 == 0)) break;
        i++;
    }

    uint64_t y;
    if (k % 2 == 1) {
        uint64_t t = (h + 1) % M % N;
        y = gcd_u64(N, t);
    } else {
        uint64_t t = ((h + 1) % M) / 2;
        y = gcd_u64(N, t % N);
    }
    return y;
}

seq_t a(idx_t n) {
    uint64_t m = A007969_a((uint64_t)n);
    return (seq_t)A007967_a(m);
}
