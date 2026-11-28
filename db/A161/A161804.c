/*
 * A161804  G.f.: A(q) = exp( Sum_{n>=1} A002129(n) * 3*A038500(n) * q^n/n ).
 * https://oeis.org/A161804
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   A(q) = exp( Sum_{n>=1} c(n) q^n/n ) with c(n) =
 *            A002129(n)*3*A038500(n); so a(0) = 1, a(n) = (1/n) *
 *            Sum_{k=1..n} c(k)*a(n-k)
 * Range:     u8 n <= 5, u16 n <= 15, u32 n <= 37, u64 n <= 37, u128 n <= 37,
 *            big any n
 * Validated: partial, pass, 38 terms through n = 37 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>
#include "../utils/mem.h"

static seq_t A002129_a(idx_t n) {
    if (n == 1) return 1;
    seq_t result = 1;
    idx_t m = n;
    idx_t e = 0;
    while (m % 2 == 0) { e++; m /= 2; }
    if (e > 0) {
        seq_t p2 = 1;
        for (idx_t i = 0; i <= e; i++) p2 *= 2;
        result *= (seq_t)3 - p2;
    }
    for (idx_t p = 3; p * p <= m; p += 2) {
        e = 0;
        while (m % p == 0) { e++; m /= p; }
        if (e > 0) {
            seq_t contrib = 1;
            seq_t p_pow = 1;
            for (idx_t i = 0; i < e; i++) {
                p_pow *= (seq_t)p;
                contrib += p_pow;
            }
            result *= contrib;
        }
    }
    if (m > 1) result *= ((seq_t)m + 1);
    return result;
}

static seq_t A038500_a(idx_t n) {
    seq_t result = 1;
    while ((n % 3U) == 0U) { result *= 3; n /= 3U; }
    return result;
}

seq_t a(idx_t n) {
    static seq_t *A = NULL;
    static seq_t *C = NULL;
    static idx_t size = 0;

    if (n + 1 > size) {
        seq_t *tA = mem_resize(seq_t, A, (size_t)(n + 1));
        seq_t *tC = mem_resize(seq_t, C, (size_t)(n + 1));
        if (!tA || !tC) abort();
        A = tA;
        C = tC;
        idx_t start = size;
        if (start == 0) {
            A[0] = 1;
            C[0] = 0;
            start = 1;
        }
        for (idx_t i = start; i <= n; ++i) {
            C[i] = A002129_a(i) * (seq_t)3 * A038500_a(i);
            seq_t s = 0;
            for (idx_t k = 1; k <= i; ++k) {
                s += C[k] * A[i - k];
            }
            A[i] = s / i;
        }
        size = n + 1;
    }
    return A[n];
}
