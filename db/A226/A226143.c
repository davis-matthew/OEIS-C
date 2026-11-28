/*
 * A226143  a(n) is the smallest k > 0 such that A000793(n)^k >= n!.
 * https://oeis.org/A226143
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = ceiling(log_m(n!)) with m = A000793(n), i.e. the least k
 *            > 0 with m^k >= n!. Computed exactly with native big integers: a
 *            Landau-function knapsack, then repeated multiplication
 * Range:     u8 n <= 9610, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>
#include <stdbool.h>

static uint32_t *a226_G = NULL;
static idx_t a226_cap = 0;
static size_t a226_L = 0;

static bool a226_greater(const uint32_t *x, const uint32_t *y, size_t L) {
    size_t i;
    for (i = L; i-- > 0;) {
        if (x[i] != y[i]) return x[i] > y[i];
    }
    return false;
}

static void a226_build(idx_t N) {
    size_t L = (size_t)(2.0 * sqrt((double)N * log((double)N + 2.0)) / 32.0) + 4;
    uint32_t *g = (uint32_t *)calloc((size_t)(N + 1) * L, sizeof(uint32_t));
    uint32_t *tmp = (uint32_t *)calloc(L, sizeof(uint32_t));
    bool *comp = (bool *)calloc((size_t)(N + 1), sizeof(bool));
    idx_t s, p, i;
    size_t j;
    for (s = 0; s <= N; s++) g[(size_t)s * L] = 1;
    for (p = 2; p <= N; p++) {
        if (comp[p]) continue;
        for (i = p * p; i <= N; i += p) comp[i] = true;
        for (s = N; s >= p; s--) {
            uint32_t *gs = g + (size_t)s * L;
            idx_t pk = p;
            while (pk <= s) {
                const uint32_t *src = g + (size_t)(s - pk) * L;
                uint64_t carry = 0;
                for (j = 0; j < L; j++) {
                    uint64_t v = (uint64_t)src[j] * (uint64_t)pk + carry;
                    tmp[j] = (uint32_t)v;
                    carry = v >> 32;
                }
                if (a226_greater(tmp, gs, L)) memcpy(gs, tmp, L * sizeof(uint32_t));
                if (pk > N / p) break;
                pk *= p;
            }
        }
    }
    free(comp);
    free(tmp);
    if (a226_G) free(a226_G);
    a226_G = g;
    a226_L = L;
    a226_cap = N;
}

seq_t a(idx_t n) {
    size_t L, lenM, lenF, lenP, i, j, cap;
    uint32_t *F, *P, *T, *M;
    uint64_t k;
    double bits;
    if (n == 0) return 1;
    if (a226_G == NULL || n > a226_cap) {
        idx_t N = a226_cap * 2;
        if (N < 1024) N = 1024;
        if (N < n) N = n;
        a226_build(N);
    }
    L = a226_L;
    M = a226_G + (size_t)n * L;
    lenM = L;
    while (lenM > 1 && M[lenM - 1] == 0) lenM--;

    bits = (double)n * (log((double)n + 2.0) / log(2.0));
    cap = (size_t)(bits / 32.0) + 8;
    F = (uint32_t *)calloc(cap, sizeof(uint32_t));
    lenF = 1;
    F[0] = 1;
    for (i = 2; i <= (size_t)n; i++) {
        uint64_t carry = 0;
        for (j = 0; j < lenF; j++) {
            uint64_t v = (uint64_t)F[j] * (uint64_t)i + carry;
            F[j] = (uint32_t)v;
            carry = v >> 32;
        }
        if (carry) F[lenF++] = (uint32_t)carry;
    }

    P = (uint32_t *)calloc(cap + lenM + 4, sizeof(uint32_t));
    T = (uint32_t *)calloc(cap + lenM + 4, sizeof(uint32_t));
    P[0] = 1;
    lenP = 1;
    k = 0;
    for (;;) {
        size_t newLen = lenP + lenM;
        uint32_t *sw;
        for (j = 0; j < newLen; j++) T[j] = 0;
        for (i = 0; i < lenP; i++) {
            uint64_t carry = 0;
            uint64_t pi = P[i];
            for (j = 0; j < lenM; j++) {
                uint64_t v = pi * (uint64_t)M[j] + (uint64_t)T[i + j] + carry;
                T[i + j] = (uint32_t)v;
                carry = v >> 32;
            }
            T[i + lenM] = (uint32_t)carry;
        }
        while (newLen > 1 && T[newLen - 1] == 0) newLen--;
        sw = P; P = T; T = sw;
        lenP = newLen;
        k++;
        if (lenP > lenF) break;
        if (lenP == lenF) {
            bool less = false;
            for (i = lenP; i-- > 0;) {
                if (P[i] != F[i]) { less = P[i] < F[i]; break; }
            }
            if (!less) break;
        }
        if (lenM == 1 && M[0] <= 1) break;
    }
    free(F);
    free(P);
    free(T);
    return (seq_t)k;
}
