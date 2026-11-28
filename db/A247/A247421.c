/*
 * A247421  The number m such that A242094(m) = A005206(A003234(n)).
 * https://oeis.org/A247421
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = m such that A242094(m) = A005206(A003234(n)); computed by
 *            search: m = v - #{j : A003249(j) <= v}, v = A005206(A003234(n))
 * Range:     u8 n <= 63, u16 n <= 63, u32 n <= 63, u64 n <= 63, u128 n <= 63,
 *            big any n
 * Validated: partial, pass, 63 terms through n = 63 (2026-11-21)
 * Helpers:   isqrt_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/isqrt_u64.h"

static uint64_t A247421_L(uint64_t m) { return (m + isqrt_u64(5 * m * m)) / 2; }
static uint64_t A247421_B(uint64_t m) { return A247421_L(m) + 2 * m; }
static uint64_t A247421_U(uint64_t m) { return A247421_L(m) + m; }

/* A003249 terms, memoized */
static uint64_t *A247421_list = NULL;
static uint64_t A247421_cnt = 0, A247421_cap = 0;
static uint64_t A247421_next = 1;

static uint64_t A247421_t(uint64_t n) {
    while (A247421_cnt < n) {
        uint64_t m = A247421_next++;
        if (A247421_U(A247421_B(m)) == A247421_B(A247421_U(m)) + 1) {
            if (A247421_cnt == A247421_cap) {
                uint64_t nc = A247421_cap ? 2 * A247421_cap : 1024;
                uint64_t *p = (uint64_t *)realloc(A247421_list, (size_t)nc * sizeof(uint64_t));
                if (!p) return 0;
                A247421_list = p;
                A247421_cap = nc;
            }
            A247421_list[A247421_cnt++] = m;
        }
    }
    return A247421_U(A247421_list[n - 1]) + 1;
}

/* A003234(n) by search */
static uint64_t A247421_k(idx_t n) {
    uint64_t count = 0, k;
    for (k = 1;; k++) {
        if (A247421_B(A247421_U(k)) + 1 == A247421_U(A247421_B(k))) {
            count++;
            if (count == n) return k;
        }
    }
}

/* Hofstadter G(k) */
static uint64_t A247421_G(uint64_t k) {
    uint64_t *g = (uint64_t *)malloc((size_t)(k + 1) * sizeof(uint64_t));
    uint64_t i, r;
    if (!g) return 0;
    g[0] = 0;
    for (i = 1; i <= k; i++) g[i] = i - g[g[i - 1]];
    r = g[k];
    free(g);
    return r;
}

seq_t a(idx_t n) {
    uint64_t k = A247421_k(n);
    uint64_t v = A247421_G(k);
    uint64_t count = 0, j = 1;
    while (A247421_t(j) <= v) {
        count++;
        j++;
    }
    return (seq_t)(v - count);
}
