/*
 * A031275  a(n)=least k such that the base 5 representation of n begins at
 *          s(k), where s=A031269.
 * https://oeis.org/A031275
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k such that the base-5 digits of n appear in s
 *            starting at s(k), s = A031269 (digit string of base-5 Fibonacci
 *            numbers F2, F3, ...); computed by building s with base-5
 *            digit-array Fibonacci and doing a substring search
 * Range:     u8 n <= 49, u16 n <= 61, u32 n <= 61, u64 n <= 61, u128 n <= 61,
 *            big any n
 * Validated: partial, pass, 61 terms through n = 61 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include <stdint.h>

static unsigned char *A031275_S = 0;
static size_t A031275_len = 0, A031275_cap = 0;
static unsigned char *A031275_P = 0, *A031275_C = 0;
static size_t A031275_pl = 0, A031275_cl = 0, A031275_fcap = 0;

static void A031275_init(void) {
    A031275_fcap = 64;
    A031275_P = (unsigned char *)calloc(A031275_fcap, 1);
    A031275_C = (unsigned char *)calloc(A031275_fcap, 1);
    A031275_P[0] = 1; A031275_pl = 1;
    A031275_C[0] = 1; A031275_cl = 1;
    A031275_cap = 1024;
    A031275_S = (unsigned char *)malloc(A031275_cap);
}

static void A031275_step(void) {
    size_t i;
    /* append current Fibonacci number, most significant digit first */
    if (A031275_len + A031275_cl > A031275_cap) {
        while (A031275_len + A031275_cl > A031275_cap) A031275_cap *= 2;
        A031275_S = (unsigned char *)realloc(A031275_S, A031275_cap);
    }
    for (i = 0; i < A031275_cl; i++)
        A031275_S[A031275_len + i] = A031275_C[A031275_cl - 1 - i];
    A031275_len += A031275_cl;
    /* advance: prev = prev + cur, then swap */
    if (A031275_cl + 2 > A031275_fcap) {
        size_t nc = A031275_fcap * 2;
        size_t k;
        A031275_P = (unsigned char *)realloc(A031275_P, nc);
        A031275_C = (unsigned char *)realloc(A031275_C, nc);
        for (k = A031275_fcap; k < nc; k++) { A031275_P[k] = 0; A031275_C[k] = 0; }
        A031275_fcap = nc;
    }
    {
        unsigned carry = 0;
        for (i = 0; i < A031275_cl; i++) {
            unsigned v = (unsigned)A031275_P[i] + A031275_C[i] + carry;
            if (v >= 5) { v -= 5; carry = 1; } else carry = 0;
            A031275_P[i] = (unsigned char)v;
        }
        size_t nl = A031275_cl;
        if (carry) { A031275_P[nl] = 1; nl++; }
        unsigned char *t = A031275_P; A031275_P = A031275_C; A031275_C = t;
        A031275_pl = A031275_cl;
        A031275_cl = nl;
    }
}

seq_t a(idx_t n) {
    unsigned char d[80];
    size_t m = 0, i, start;
    idx_t t = n;
    if (n == 0) return 0;
    if (!A031275_S) A031275_init();
    while (t > 0) { d[m++] = (unsigned char)(t % 5); t /= 5; }
    for (i = 0; i < m / 2; i++) {
        unsigned char x = d[i]; d[i] = d[m - 1 - i]; d[m - 1 - i] = x;
    }
    for (start = 0;; start++) {
        while (A031275_len < start + m) A031275_step();
        if (memcmp(A031275_S + start, d, m) == 0) return (seq_t)(start + 1);
    }
}
