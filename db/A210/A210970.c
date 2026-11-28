/*
 * A210970  Total area of the shadows of the three views of a
 *          three-dimensional version of the modular table of partitions with
 *          n sections, where the area of the shadows are A006128(n),
 *          A006128(n) and A000217(n).
 * https://oeis.org/A210970
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 2*A006128(n) + A000217(n), with A000217(n) = n*(n+1)/2
 * Range:     u8 n <= 8, u16 n <= 27, u32 n <= 94, u64 n <= 344,
 *            u128 n <= 1298, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *A006128_alloc_zero(idx_t len) {
    seq_t *p = mem_new(seq_t, (size_t)len);
    for (idx_t i = 0; i < len; i++) p[i] = 0;
    return p;
}

static void A006128_release(seq_t *v, idx_t len) {
    for (idx_t i = 0; i < len; i++) v[i] = 0;
    mem_free(v);
}

static idx_t A006128_divisor_count(idx_t m) {
    idx_t c = 0;
    for (idx_t i = 1; i * i <= m; i++) {
        if (m % i == 0) c += (i * i == m) ? 1 : 2;
    }
    return c;
}

static seq_t *A006128_P = 0;
static idx_t A006128_Plen = 0;

static void A006128_ensure_p(idx_t n) {
    if (n < A006128_Plen) return;
    idx_t newlen = n + 1;
    if (newlen < 2 * A006128_Plen) newlen = 2 * A006128_Plen;
    seq_t *q = A006128_alloc_zero(newlen);
    for (idx_t i = 0; i < A006128_Plen; i++) q[i] = A006128_P[i];
    if (A006128_P) A006128_release(A006128_P, A006128_Plen);
    A006128_P = q;
    idx_t start = A006128_Plen;
    A006128_Plen = newlen;
    for (idx_t i = start; i < A006128_Plen; i++) {
        if (i == 0) { A006128_P[0] = 1; continue; }
        seq_t pos = 0, neg = 0;
        for (idx_t k = 1;; k++) {
            idx_t g1 = k * (3 * k - 1) / 2;
            if (g1 > i) break;
            idx_t g2 = k * (3 * k + 1) / 2;
            if (k & 1) {
                pos += A006128_P[i - g1];
                if (g2 <= i) pos += A006128_P[i - g2];
            } else {
                neg += A006128_P[i - g1];
                if (g2 <= i) neg += A006128_P[i - g2];
            }
        }
        A006128_P[i] = pos - neg;
    }
}

static seq_t A006128_a(idx_t n) {
    if (n == 0) return 0;
    A006128_ensure_p(n);
    seq_t result = 0;
    for (idx_t m = 1; m <= n; m++) {
        result += (seq_t)A006128_divisor_count(m) * A006128_P[n - m];
    }
    return result;
}

seq_t a(idx_t n) {
    seq_t m = (seq_t)n;
    seq_t tri;
    if (n % 2 == 0) tri = (m / 2) * (m + 1);
    else tri = m * ((m + 1) / 2);
    return 2 * A006128_a(n) + tri;
}
