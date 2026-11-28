/*
 * A267060  a(n) = number of different ways to seat a set of n married
 *          male-female couples at a round table so that men and women
 *          alternate and every man is separated by at least d = 2 men from
 *          his wife.
 * https://oeis.org/A267060
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (n-1)! * A004307(n), where A004307(n) = Sum_{j=0..n}
 *            (-1)^j * r_j(n) * (n-j)! (r_j = non-attacking rook placements on
 *            the cyclic band of width 4, via transfer-matrix DP); a(n) = 0
 *            for n < 5
 * Range:     u8 n <= 6, u16 n <= 7, u32 n <= 9, u64 n <= 14, u128 n <= 21,
 *            big any n
 * Validated: full, pass, 253 terms through n = 253 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t *A004307_alloc_zero(idx_t len) {
    seq_t *p = mem_new(seq_t, (size_t)len);
    for (idx_t i = 0; i < len; i++) p[i] = 0;
    return p;
}

static void A004307_release(seq_t *v, idx_t len) {
    for (idx_t i = 0; i < len; i++) v[i] = 0;
    mem_free(v);
}

static seq_t A004307_a(idx_t n) {
    if (n < 4) return 0;
    idx_t L = n + 2;
    idx_t total = (idx_t)64 * L;
    seq_t *cur = A004307_alloc_zero(total);
    seq_t *nxt = A004307_alloc_zero(total);
    idx_t s, m, i, j, d, k;

    for (s = 0; s < 8; ++s) cur[(s * 8 + s) * L] = 1;

    for (i = 0; i < n; ++i) {
        for (k = 0; k < 64; ++k)
            for (j = 0; j <= i + 1 && j < L; ++j)
                nxt[k * L + j] = 0;
        for (s = 0; s < 8; ++s) {
            for (m = 0; m < 8; ++m) {
                seq_t *src = cur + (s * 8 + m) * L;
                for (j = 0; j <= i; ++j) {
                    if (src[j] == 0) continue;
                    unsigned w = (unsigned)m;
                    nxt[(s * 8 + (w >> 1)) * L + j] += src[j];
                    for (d = 0; d < 4; ++d) {
                        if (!((w >> d) & 1u)) {
                            unsigned w2 = w | (1u << d);
                            nxt[(s * 8 + (w2 >> 1)) * L + j + 1] += src[j];
                        }
                    }
                }
            }
        }
        seq_t *t = cur; cur = nxt; nxt = t;
    }

    seq_t pos = 0, neg = 0;
    seq_t f = 1;
    for (j = n + 1; j-- > 0;) {
        if (j < n) f *= (seq_t)(n - j);
        seq_t r = 0;
        for (s = 0; s < 8; ++s) r += cur[(s * 8 + s) * L + j];
        if (r == 0) continue;
        if (j % 2 == 0) pos += r * f;
        else neg += r * f;
    }

    A004307_release(cur, total);
    A004307_release(nxt, total);
    return pos - neg;
}

seq_t a(idx_t n) {
    if (n < 5) return 0;
    seq_t F = A004307_a(n);
    seq_t fact = 1;
    for (idx_t i = 2; i < n; i++) fact *= (seq_t)i;
    return fact * F;
}
