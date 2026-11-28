/*
 * A396908  Number of decimal places which are known after using n terms of
 *          A390946 and treating them as the coefficients of a continued
 *          fraction.
 * https://oeis.org/A396908
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = number of leading digits shared (counting the
 *            integer-part 0) by the decimal expansions of [0;t1..tn] and
 *            [0;t1..tn,1], t = A390946; computed with exact big-integer
 *            convergents and parallel long division
 * Range:     u8 n <= 290, u16 n <= 5049, u32 n <= 5130, u64 n <= 5216,
 *            u128 n <= 5227, big any n
 * Validated: full, timeout, 5228 terms through n = 5227 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stddef.h>

static void A396908_mul_add(uint32_t *dst, const uint32_t *a, uint64_t t, const uint32_t *b, size_t L)
{
    uint64_t carry = 0;
    for (size_t k = 0; k < L; ++k) {
        /* t < 2^32 assumed */
        unsigned __int128 tmp = 0; (void)tmp;
        uint64_t lo = (uint64_t)(uint32_t)t * a[k] + b[k] + carry;
        dst[k] = (uint32_t)lo;
        carry = lo >> 32;
    }
}

static bool A396908_ge(const uint32_t *R, const uint32_t *Q, size_t L)
{
    for (size_t k = L; k-- > 0;) {
        if (R[k] != Q[k]) return R[k] > Q[k];
    }
    return true;
}

static void A396908_sub(uint32_t *R, const uint32_t *Q, size_t L)
{
    int64_t borrow = 0;
    for (size_t k = 0; k < L; ++k) {
        int64_t t = (int64_t)R[k] - (int64_t)Q[k] - borrow;
        if (t < 0) { t += ((int64_t)1 << 32); borrow = 1; } else borrow = 0;
        R[k] = (uint32_t)t;
    }
}

static unsigned A396908_digit(uint32_t *R, const uint32_t *Q, size_t L)
{
    uint64_t carry = 0;
    for (size_t k = 0; k < L; ++k) {
        uint64_t t = (uint64_t)R[k] * 10 + carry;
        R[k] = (uint32_t)t; carry = t >> 32;
    }
    unsigned d = 0;
    while (A396908_ge(R, Q, L)) { A396908_sub(R, Q, L); ++d; }
    return d;
}

seq_t a(idx_t n)
{
    if (n < 2) return 0;
    size_t N = (size_t)n;

    /* generate terms of A390946 */
    uint64_t *terms = (uint64_t *)malloc(N * sizeof(uint64_t));
    size_t pcap = 64, pn = 0;
    uint32_t *pr = (uint32_t *)malloc(pcap * sizeof(uint32_t));
    if (!terms || !pr) abort();
    pr[pn++] = 2;
    size_t cnt = 0, d = 1, i = 0;
    uint64_t maxt = 1;
    while (cnt < N) {
        while (pn <= d) {
            uint32_t c = pr[pn - 1] + 1;
            for (;; ++c) {
                bool ok = true;
                for (size_t k = 0; k < pn; ++k) {
                    uint64_t p2 = (uint64_t)pr[k] * pr[k];
                    if (p2 > c) break;
                    if (c % pr[k] == 0) { ok = false; break; }
                }
                if (ok) break;
            }
            if (pn == pcap) {
                pcap *= 2;
                pr = (uint32_t *)realloc(pr, pcap * sizeof(uint32_t));
                if (!pr) abort();
            }
            pr[pn++] = c;
        }
        uint64_t num = pr[i], den = pr[d];
        while (num > 0 && cnt < N) {
            uint64_t q = den / num, r = den % num;
            terms[cnt++] = q;
            if (q > maxt) maxt = q;
            den = num; num = r;
        }
        ++i;
        if (i == d) { i = 0; ++d; }
    }

    unsigned bits = 1;
    while (((uint64_t)1 << bits) <= maxt) ++bits;
    bits += 1;
    size_t L = (N * bits) / 32 + 4;

    uint32_t *P1 = (uint32_t *)calloc(L + 1, sizeof(uint32_t));
    uint32_t *P2 = (uint32_t *)calloc(L + 1, sizeof(uint32_t));
    uint32_t *Q1 = (uint32_t *)calloc(L + 1, sizeof(uint32_t));
    uint32_t *Q2 = (uint32_t *)calloc(L + 1, sizeof(uint32_t));
    if (!P1 || !P2 || !Q1 || !Q2) abort();
    P2[0] = 1; Q1[0] = 1;
    for (size_t k = 0; k < N; ++k) {
        A396908_mul_add(P2, P1, terms[k], P2, L);
        A396908_mul_add(Q2, Q1, terms[k], Q2, L);
        uint32_t *t;
        t = P1; P1 = P2; P2 = t;
        t = Q1; Q1 = Q2; Q2 = t;
    }
    /* x = P1/Q1, y = (P1+P2)/(Q1+Q2) */
    size_t M = L + 1;
    uint32_t *Y = (uint32_t *)calloc(M, sizeof(uint32_t));
    uint32_t *QY = (uint32_t *)calloc(M, sizeof(uint32_t));
    if (!Y || !QY) abort();
    uint64_t c1 = 0, c2 = 0;
    for (size_t k = 0; k < M; ++k) {
        uint64_t s = (uint64_t)P1[k] + P2[k] + c1;
        Y[k] = (uint32_t)s; c1 = s >> 32;
        uint64_t u = (uint64_t)Q1[k] + Q2[k] + c2;
        QY[k] = (uint32_t)u; c2 = u >> 32;
    }
    /* P1,Q1 already have M limbs (top limb zero) */
    uint64_t count = 1; /* integer part 0 agrees */
    for (;;) {
        unsigned d1 = A396908_digit(P1, Q1, M);
        unsigned d2 = A396908_digit(Y, QY, M);
        if (d1 != d2) break;
        ++count;
    }
    free(terms); free(pr); free(P1); free(P2); free(Q1); free(Q2); free(Y); free(QY);
    return (seq_t)count;
}
