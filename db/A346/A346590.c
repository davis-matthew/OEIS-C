/*
 * A346590  Decimal expansion of lim_{n->infinity} A262957(n)/A263295(n).
 * https://oeis.org/A346590
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, cons
 * Formula:   a(n) = n-th decimal digit of x = 1 - 1/(2 + 1/(3 - 1/(4 + 1/(5 -
 *            ...)))) = 0.57663338973..., which is lim A262957(m)/A263295(m).
 *            The code evaluates the continued fraction exactly as a
 *            big-integer fraction p/q, truncated deep enough, then extracts
 *            digits of (p-q)/p by long division
 * Range:     u8 n <= 89, u16 n <= 89, u32 n <= 89, u64 n <= 89, u128 n <= 89,
 *            big any n
 * Validated: partial, pass, 90 terms through n = 89 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define A346590_BASE 1000000000u

static int A346590_cmp(const uint32_t *a, const uint32_t *b, size_t L) {
    for (size_t i = L; i-- > 0;) {
        if (a[i] != b[i]) return a[i] < b[i] ? -1 : 1;
    }
    return 0;
}

static void A346590_sub(uint32_t *a, const uint32_t *b, size_t L) {
    int64_t borrow = 0;
    for (size_t i = 0; i < L; i++) {
        int64_t v = (int64_t)a[i] - (int64_t)b[i] - borrow;
        if (v < 0) { v += A346590_BASE; borrow = 1; } else borrow = 0;
        a[i] = (uint32_t)v;
    }
}

seq_t a(idx_t n) {
    /* choose depth K so that K! exceeds 10^(n+40) */
    double target = (double)n + 40.0, s = 0.0;
    unsigned long K = 1;
    while (s < target) { K++; s += log10((double)K); }

    size_t L = (size_t)((target + 30.0) / 9.0) + 4;
    uint32_t *P = (uint32_t *)calloc(L, sizeof(uint32_t));
    uint32_t *Q = (uint32_t *)calloc(L, sizeof(uint32_t));
    uint32_t *T = (uint32_t *)calloc(L, sizeof(uint32_t));
    uint32_t *R = (uint32_t *)calloc(L, sizeof(uint32_t));

    /* G(K+1) = K+1 (+-1 omitted as truncation; error is negligible) */
    P[0] = (uint32_t)(K + 1);
    Q[0] = 1;
    for (unsigned long j = K; j >= 2; --j) {
        /* T = j*P +/- Q ; new Q = P ; new P = T */
        uint64_t carry = 0;
        for (size_t i = 0; i < L; i++) {
            uint64_t v = (uint64_t)P[i] * j + carry;
            T[i] = (uint32_t)(v % A346590_BASE);
            carry = v / A346590_BASE;
        }
        if (j & 1) {
            A346590_sub(T, Q, L);
        } else {
            uint64_t c = 0;
            for (size_t i = 0; i < L; i++) {
                uint64_t v = (uint64_t)T[i] + Q[i] + c;
                if (v >= A346590_BASE) { v -= A346590_BASE; c = 1; } else c = 0;
                T[i] = (uint32_t)v;
            }
        }
        uint32_t *tmp = Q; Q = P; P = T; T = tmp;
    }

    /* x = (P-Q)/P */
    memcpy(R, P, L * sizeof(uint32_t));
    A346590_sub(R, Q, L);

    int d = 0;
    for (idx_t i = 0; i <= n; i++) {
        uint64_t carry = 0;
        for (size_t k = 0; k < L; k++) {
            uint64_t v = (uint64_t)R[k] * 10u + carry;
            R[k] = (uint32_t)(v % A346590_BASE);
            carry = v / A346590_BASE;
        }
        d = 0;
        while (A346590_cmp(R, P, L) >= 0) {
            A346590_sub(R, P, L);
            d++;
        }
    }

    free(P); free(Q); free(T); free(R);
    return (seq_t)d;
}
