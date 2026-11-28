/*
 * A267219  Expansion of exp( Sum_{n >= 1} A002895(n)*x^n/n ).
 * https://oeis.org/A267219
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   n*a(n) = Sum_{k=0..n-1} A002895(n-k)*a(k), a(0) = 1, where *
 *            A002895 (Domb numbers) satisfies n^3*D(n) =
 *            2*(2n-1)*(5n^2-5n+2)*D(n-1) * - 64*(n-1)^3*D(n-2), D(0) = 1,
 *            D(1) = 4. Fixed-width builds do the * computation in 320-bit
 *            integers so that n*a(n) and D(n) never overflow
 * Range:     u8 n <= 3, u16 n <= 5, u32 n <= 10, u64 n <= 18, u128 n <= 35,
 *            big any n
 * Validated: full, pass, 201 terms through n = 200 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

#define A267219_L 10

typedef struct { uint32_t w[A267219_L]; } A267219_big;

static int A267219_fixed_width(void) {
    seq_t x = (seq_t)1;
    int i;
    for (i = 0; i < 130; i++) x = x * 2;
    return x == 0;
}

static void A267219_set_small(A267219_big *x, uint32_t v) {
    int i;
    for (i = 0; i < A267219_L; i++) x->w[i] = 0;
    x->w[0] = v;
}

static void A267219_mul_small(A267219_big *x, uint32_t m) {
    uint64_t carry = 0;
    int i;
    for (i = 0; i < A267219_L; i++) {
        uint64_t t = (uint64_t)x->w[i] * m + carry;
        x->w[i] = (uint32_t)t;
        carry = t >> 32;
    }
}

static void A267219_div_small(A267219_big *x, uint32_t d) {
    uint64_t rem = 0;
    int i;
    for (i = A267219_L - 1; i >= 0; i--) {
        uint64_t cur = (rem << 32) | x->w[i];
        x->w[i] = (uint32_t)(cur / d);
        rem = cur % d;
    }
}

static void A267219_sub(A267219_big *x, const A267219_big *y) {
    uint64_t borrow = 0;
    int i;
    for (i = 0; i < A267219_L; i++) {
        uint64_t yi = (uint64_t)y->w[i] + borrow;
        uint64_t xi = x->w[i];
        if (xi >= yi) { x->w[i] = (uint32_t)(xi - yi); borrow = 0; }
        else { x->w[i] = (uint32_t)(xi + ((uint64_t)1 << 32) - yi); borrow = 1; }
    }
}

static void A267219_mul_acc(A267219_big *acc, const A267219_big *x, const A267219_big *y) {
    int i, j;
    for (i = 0; i < A267219_L; i++) {
        uint64_t carry = 0;
        if (x->w[i] == 0) continue;
        for (j = 0; i + j < A267219_L; j++) {
            uint64_t t = (uint64_t)x->w[i] * y->w[j] + acc->w[i + j] + carry;
            acc->w[i + j] = (uint32_t)t;
            carry = t >> 32;
        }
    }
}

static seq_t A267219_to_seq(const A267219_big *x) {
    seq_t r = (seq_t)0;
    int i, b;
    for (i = 3; i >= 0; i--)
        for (b = 3; b >= 0; b--) {
            r = (seq_t)(r * (seq_t)256);
            r = (seq_t)(r + (seq_t)((x->w[i] >> (8 * b)) & 0xFFu));
        }
    return r;
}

static seq_t A267219_fixed(idx_t n) {
    size_t sz = (size_t)n + 1;
    A267219_big *D = (A267219_big *)calloc(sz, sizeof(A267219_big));
    A267219_big *A = (A267219_big *)calloc(sz, sizeof(A267219_big));
    idx_t i, k;
    seq_t r;
    A267219_set_small(&D[0], 1);
    if (n >= 1) A267219_set_small(&D[1], 4);
    for (i = 2; i <= n; i++) {
        A267219_big t1 = D[i - 1], t2 = D[i - 2];
        uint64_t ii = (uint64_t)i;
        A267219_mul_small(&t1, 2);
        A267219_mul_small(&t1, (uint32_t)(2 * ii - 1));
        A267219_mul_small(&t1, (uint32_t)(5 * ii * ii - 5 * ii + 2));
        A267219_mul_small(&t2, 64);
        A267219_mul_small(&t2, (uint32_t)(ii - 1));
        A267219_mul_small(&t2, (uint32_t)(ii - 1));
        A267219_mul_small(&t2, (uint32_t)(ii - 1));
        A267219_sub(&t1, &t2);
        A267219_div_small(&t1, (uint32_t)ii);
        A267219_div_small(&t1, (uint32_t)ii);
        A267219_div_small(&t1, (uint32_t)ii);
        D[i] = t1;
    }
    A267219_set_small(&A[0], 1);
    for (i = 1; i <= n; i++) {
        A267219_big s;
        A267219_set_small(&s, 0);
        for (k = 0; k < i; k++) A267219_mul_acc(&s, &D[i - k], &A[k]);
        A267219_div_small(&s, (uint32_t)i);
        A[i] = s;
    }
    r = A267219_to_seq(&A[n]);
    free(D);
    free(A);
    return r;
}

seq_t a(idx_t n) {
    if (n == 0) return (seq_t)1;
    if (A267219_fixed_width()) return A267219_fixed(n);
    {
        seq_t *D = mem_new(seq_t, (size_t)n + 1);
        seq_t *A = mem_new(seq_t, (size_t)n + 1);
        idx_t i, k;
        seq_t r;
        D[0] = (seq_t)1;
        D[1] = (seq_t)4;
        for (i = 2; i <= n; i++) {
            seq_t ni = (seq_t)i;
            seq_t im = ni - 1;
            seq_t t1 = (seq_t)2 * (2 * ni - 1) * (5 * ni * ni - 5 * ni + 2) * D[i - 1];
            seq_t t2 = (seq_t)64 * im * im * im * D[i - 2];
            D[i] = (t1 - t2) / (ni * ni * ni);
        }
        A[0] = (seq_t)1;
        for (i = 1; i <= n; i++) {
            seq_t s = (seq_t)0;
            for (k = 0; k < i; k++) s += D[i - k] * A[k];
            A[i] = s / (seq_t)i;
        }
        r = A[n];
        mem_free(D);
        mem_free(A);
        return r;
    }
}
