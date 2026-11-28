/*
 * A116989  a(n) = b(A000579(n+6)) with b(n) = Sum{d|n}
 *          d*(d+1)*(d+2)*(d+3)*(d+4)*(d+5)/720.
 * https://oeis.org/A116989
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = b(C(n+6,6)), b(m) = Sum_{d|m} C(d+5,6); C(n+6,6) is
 *            factored via Legendre's formula and its divisors are enumerated
 * Range:     u8 n <= 0, u16 n <= 1, u32 n <= 3, u64 n <= 8, u128 n <= 12,
 *            big any n
 * Validated: partial, pass, 13 terms through n = 12 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static uint64_t *A116989_pr;
static int *A116989_ex;
static size_t A116989_cnt;

static seq_t A116989_c6(seq_t d) {
    /* C(d+5,6) computed multiplicatively */
    seq_t r = 1;
    for (int i = 1; i <= 6; i++) {
        r = r * (d + (seq_t)(6 - i)) / (seq_t)i;
    }
    return r;
}

static uint64_t A116989_leg(uint64_t N, uint64_t p) {
    uint64_t e = 0;
    while (N) { N /= p; e += N; }
    return e;
}

static seq_t A116989_rec(size_t k, seq_t cur) {
    if (k == A116989_cnt) return A116989_c6(cur);
    seq_t s = 0;
    seq_t v = cur;
    for (int e = 0; e <= A116989_ex[k]; e++) {
        s += A116989_rec(k + 1, v);
        v = v * (seq_t)A116989_pr[k];
    }
    return s;
}

seq_t a(idx_t n) {
    uint64_t N = (uint64_t)n + 6;
    char *comp = (char *)calloc((size_t)N + 1, 1);
    A116989_pr = (uint64_t *)malloc(sizeof(uint64_t) * ((size_t)N + 1));
    A116989_ex = (int *)malloc(sizeof(int) * ((size_t)N + 1));
    A116989_cnt = 0;
    for (uint64_t p = 2; p <= N; p++) {
        if (comp[p]) continue;
        for (uint64_t q = p * p; q <= N; q += p) comp[q] = 1;
        uint64_t e = A116989_leg(N, p) - A116989_leg(6, p) - A116989_leg(N - 6, p);
        if (e > 0) {
            A116989_pr[A116989_cnt] = p;
            A116989_ex[A116989_cnt] = (int)e;
            A116989_cnt++;
        }
    }
    seq_t res = A116989_rec(0, 1);
    free(comp);
    free(A116989_pr);
    free(A116989_ex);
    return res;
}
