/*
 * A176426  Decimal expansion of the product 1/(1 - 1/A000668(n)^2), n= 1 to
 *          infinity.
 * https://oeis.org/A176426
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, cons
 * Formula:   a(n) = n-th digit of prod_{k>=1} 1/(1-1/A000668(k)^2); uses
 *            M^2-1 = 2^(p+1)*(2^(p-1)-1) for M = 2^p-1 and binary fixed-point
 *            shifts, then extracts decimal digits
 * Range:     u8 n <= 101, u16 n <= 101, u32 n <= 101, u64 n <= 101,
 *            u128 n <= 101, big any n
 * Validated: partial, pass, 101 terms through n = 101 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static const unsigned mers_exp[] = {
    2, 3, 5, 7, 13, 17, 19, 31, 61, 89, 107, 127, 521, 607, 1279, 2203, 2281,
    3217, 4253, 4423, 9689, 9941, 11213, 19937, 21701, 23209, 44497, 86243,
    110503, 132049, 216091
};

static void a176426_shr(uint32_t *x, size_t len, unsigned s) {
    size_t ws = s / 32, i;
    unsigned bs = s % 32;
    for (i = 0; i < len; i++) {
        uint32_t lo = (i + ws < len) ? x[i + ws] : 0;
        uint32_t hi = (i + ws + 1 < len) ? x[i + ws + 1] : 0;
        x[i] = bs ? (uint32_t)((lo >> bs) | (hi << (32 - bs))) : lo;
    }
}

static int a176426_iszero(const uint32_t *x, size_t len) {
    size_t i;
    for (i = 0; i < len; i++) if (x[i]) return 0;
    return 1;
}

static void a176426_add(uint32_t *x, const uint32_t *y, size_t len) {
    uint64_t c = 0;
    size_t i;
    for (i = 0; i < len; i++) {
        uint64_t s = (uint64_t)x[i] + y[i] + c;
        x[i] = (uint32_t)s;
        c = s >> 32;
    }
}

seq_t a(idx_t n) {
    size_t W = (size_t)(((double)n + 20.0) * 3.33 / 32.0) + 4;
    size_t len = W + 1, i, k;
    unsigned F = (unsigned)(W * 32);
    uint32_t *P = (uint32_t *)calloc(len, sizeof(uint32_t));
    uint32_t *T = (uint32_t *)calloc(len, sizeof(uint32_t));
    uint32_t *acc = (uint32_t *)calloc(len, sizeof(uint32_t));
    unsigned digit = 0;
    idx_t d;
    P[W] = 1;
    for (k = 0; k < sizeof(mers_exp) / sizeof(mers_exp[0]); k++) {
        unsigned p = mers_exp[k], q = p - 1;
        if (2 * p > F + 8) break;
        memcpy(T, P, len * sizeof(uint32_t));
        a176426_shr(T, len, p + 1);
        memset(acc, 0, len * sizeof(uint32_t));
        if (q == 1) {
            memcpy(acc, T, len * sizeof(uint32_t));
        } else {
            while (!a176426_iszero(T, len)) {
                a176426_shr(T, len, q);
                a176426_add(acc, T, len);
            }
        }
        a176426_add(P, acc, len);
    }
    digit = P[W];
    for (d = 1; d < n; d++) {
        uint64_t c = 0;
        P[W] = 0;
        for (i = 0; i < W; i++) {
            uint64_t v = (uint64_t)P[i] * 10 + c;
            P[i] = (uint32_t)v;
            c = v >> 32;
        }
        digit = (unsigned)c;
    }
    free(P);
    free(T);
    free(acc);
    return (seq_t)digit;
}
