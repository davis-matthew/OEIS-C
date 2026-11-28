/*
 * A036674  G.f.: A(x) = (1/2)*x*(B(x)^2+B(x^2)), where B(x) = g.f. for
 *          A000600.
 * https://oeis.org/A036674
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   A(x) = (1/2)*x*(B(x)^2 + B(x^2)), where B(x) = g.f. of A000600;
 *            a(0) = 0
 * Range:     u8 n <= 15, u16 n <= 20, u32 n <= 31, u64 n <= 34, u128 n <= 34,
 *            big any n
 * Validated: partial, pass, 35 terms through n = 34 (2026-11-21)
 * Helpers:   mem, triangular_seq
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/triangular_seq.h"
#include "../utils/mem.h"

static seq_t *A000600_alloc_zero(idx_t len) {
    seq_t *p = mem_new(seq_t, (size_t)len);
    for (idx_t i = 0; i < len; i++) p[i] = 0;
    return p;
}

static seq_t *A000600_Cc = 0, *A000600_Q2 = 0, *A000600_Q3 = 0;
static idx_t A000600_have = 0, A000600_cap = 0;
static int A000600_big_mode = -1;
static seq_t A000600_inv3;

static void A000600_setup(void) {
    seq_t x = 1;
    int i;
    for (i = 0; i < 200; i++) x <<= 1;
    A000600_big_mode = (x != 0) ? 1 : 0;
    if (!A000600_big_mode) {
        seq_t v = 3;
        for (i = 0; i < 8; i++) {
            seq_t t = v * 3;
            t = (seq_t)2 - t;
            v = v * t;
        }
        A000600_inv3 = v;
    }
}

static void A000600_ensure(idx_t need) {
    idx_t w, i, j;
    if (need <= A000600_have) return;
    if (need > A000600_cap) {
        idx_t nc = A000600_cap * 2;
        if (nc < need) nc = need;
        if (nc < 16) nc = 16;
        seq_t *nC = A000600_alloc_zero(nc), *n2 = A000600_alloc_zero(nc), *n3 = A000600_alloc_zero(nc);
        for (i = 0; i < A000600_have; i++) {
            nC[i] = A000600_Cc[i]; n2[i] = A000600_Q2[i]; n3[i] = A000600_Q3[i];
        }
        A000600_Cc = nC; A000600_Q2 = n2; A000600_Q3 = n3;
        A000600_cap = nc;
    }
    if (A000600_have == 0) {
        A000600_Cc[0] = 0; A000600_Q2[0] = 0; A000600_Q3[0] = 0;
        A000600_have = 1;
    }
    for (w = A000600_have; w < need; w++) {
        seq_t c = A000600_Cc[w - 1];
        c += A000600_Q2[w - 1];
        c += A000600_Q3[w - 1];
        if (w == 1) c += 1;
        A000600_Cc[w] = c;

        seq_t s2 = 0;
        for (i = 1; 2 * i < w; i++) s2 += A000600_Cc[i] * A000600_Cc[w - i];
        if (w % 2 == 0) s2 += triangular_seq(A000600_Cc[w / 2]);
        A000600_Q2[w] = s2;

        seq_t s3 = 0;
        for (i = 1; i + 2 <= w; i++) s3 += A000600_Cc[i] * A000600_Q2[w - i];
        for (j = 1; 2 * j < w; j++) s3 += A000600_Cc[w - 2 * j] * A000600_Cc[j];
        if (w % 3 == 0) s3 += A000600_Cc[w / 3];
        if (A000600_big_mode) A000600_Q3[w] = s3 / 3;
        else A000600_Q3[w] = s3 * A000600_inv3;
    }
    A000600_have = need;
}

static seq_t A000600_a(idx_t n) {
    if (n == 0) return 0;
    if (A000600_big_mode < 0) A000600_setup();
    A000600_ensure(n);
    return A000600_Q3[n - 1];
}

seq_t a(idx_t n) {
    if (n == 0) return 0;
    idx_t m = n - 1;
    seq_t s = 0;
    for (idx_t i = 0; 2 * i < m; i++) {
        s += A000600_a(i) * A000600_a(m - i);
    }
    if (m % 2 == 0) s += triangular_seq(A000600_a(m / 2));
    return s;
}
