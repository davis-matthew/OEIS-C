/*
 * A081739  a(n) = (-1/2^n)*(A000367(2^n)+1).
 * https://oeis.org/A081739
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (-1/2^n)*(A000367(2^n)+1) = (|A000367(2^n)|-1)/2^n for
 *            n>=1, where A000367(m) = numerator(B_{2m}) via tangent numbers
 * Range:     u8 n <= 2, u16 n <= 3, u32 n <= 3, u64 n <= 4, u128 n <= 4,
 *            big any n
 * Validated: partial, pass, 6 terms through n = 6 (2026-11-21)
 * Helpers:   bit_length_u64, is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "../utils/bit_length_u64.h"
#include "../utils/is_prime_u64.h"

static void b367_lin(uint32_t *y, size_t *ly, const uint32_t *x, size_t lx,
                     uint64_t a, uint64_t b) {
    size_t m = lx > *ly ? lx : *ly, i;
    uint64_t carry = 0;
    for (i = 0; i < m; i++) {
        uint64_t xi = i < lx ? x[i] : 0;
        uint64_t yi = i < *ly ? y[i] : 0;
        uint64_t v = a * xi + b * yi + carry;
        y[i] = (uint32_t)v;
        carry = v >> 32;
    }
    while (carry) {
        y[m++] = (uint32_t)carry;
        carry >>= 32;
    }
    while (m > 0 && y[m - 1] == 0) m--;
    *ly = m;
}

static void b367_mul_small(uint32_t *x, size_t *lx, uint64_t m) {
    size_t i;
    uint64_t carry = 0;
    for (i = 0; i < *lx; i++) {
        uint64_t v = (uint64_t)x[i] * m + carry;
        x[i] = (uint32_t)v;
        carry = v >> 32;
    }
    while (carry) {
        x[(*lx)++] = (uint32_t)carry;
        carry >>= 32;
    }
}

static uint32_t **b367_T = NULL;
static size_t *b367_len = NULL;
static size_t b367_N = 0;

static void b367_build(size_t N) {
    size_t j, k;
    uint64_t bits = 0;
    if (b367_T) {
        for (j = 0; j <= b367_N; j++) free(b367_T[j]);
        free(b367_T);
        free(b367_len);
    }
    b367_T = (uint32_t **)calloc(N + 1, sizeof(uint32_t *));
    b367_len = (size_t *)calloc(N + 1, sizeof(size_t));
    for (j = 1; j <= N; j++) {
        size_t cap;
        bits += (uint64_t)bit_length_u64(2 * j - 1) + (uint64_t)bit_length_u64(2 * j);
        cap = (size_t)((bits + 4 * (uint64_t)j + 2) / 32 + 2);
        b367_T[j] = (uint32_t *)calloc(cap, sizeof(uint32_t));
    }
    b367_T[1][0] = 1;
    b367_len[1] = 1;
    for (k = 2; k <= N; k++)
        b367_lin(b367_T[k], &b367_len[k], b367_T[k - 1], b367_len[k - 1], k - 1, 0);
    for (k = 2; k <= N; k++)
        for (j = k; j <= N; j++)
            b367_lin(b367_T[j], &b367_len[j], b367_T[j - 1], b367_len[j - 1],
                     j - k, j - k + 2);
    b367_N = N;
}

seq_t a(idx_t n) {
    size_t nn, lx, cap, i, ld, qlen, sh, ls, bs, rl;
    uint64_t two_n, d, extra_bits, m;
    uint32_t *X, *D, *Q, d0, inv;
    seq_t r;
    if (n == 0) return (seq_t)0;
    m = (uint64_t)1 << (unsigned)n;
    nn = (size_t)m;
    if (nn > b367_N) {
        size_t newN = b367_N + b367_N / 2;
        if (newN < nn) newN = nn;
        b367_build(newN);
    }
    two_n = 2 * m;

    extra_bits = 64 + (uint64_t)bit_length_u64(m);
    for (d = 1; d <= two_n; d++)
        if (two_n % d == 0) extra_bits += (uint64_t)bit_length_u64(d + 1) + 1;
    cap = b367_len[nn] + (size_t)(extra_bits / 32) + 4;
    X = (uint32_t *)calloc(cap, sizeof(uint32_t));
    memcpy(X, b367_T[nn], b367_len[nn] * sizeof(uint32_t));
    lx = b367_len[nn];

    b367_mul_small(X, &lx, m);
    for (d = 1; d <= two_n; d++)
        if (two_n % d == 0 && is_prime_u64(d + 1))
            b367_mul_small(X, &lx, d + 1);

    sh = (size_t)(two_n - 1);
    ls = sh / 32;
    bs = sh % 32;
    for (i = 0; i + ls < lx; i++) {
        uint64_t lo = X[i + ls];
        uint64_t hi = (i + ls + 1 < lx) ? X[i + ls + 1] : 0;
        X[i] = (uint32_t)(((hi << 32) | lo) >> bs);
    }
    lx = lx > ls ? lx - ls : 0;
    for (i = lx; i < cap; i++) X[i] = 0;
    while (lx > 0 && X[lx - 1] == 0) lx--;

    ld = (size_t)((two_n + 31) / 32);
    D = (uint32_t *)calloc(ld, sizeof(uint32_t));
    for (i = 0; i < ld; i++) D[i] = 0xFFFFFFFFu;
    if (two_n % 32) D[ld - 1] = (uint32_t)((1ULL << (two_n % 32)) - 1);
    d0 = D[0];
    inv = d0;
    for (i = 0; i < 5; i++) inv *= 2u - d0 * inv;
    qlen = lx >= ld ? lx - ld + 1 : 0;
    Q = (uint32_t *)calloc(qlen + 2, sizeof(uint32_t));
    for (i = 0; i < qlen; i++) {
        uint32_t q = X[i] * inv;
        uint64_t carry = 0, borrow = 0;
        size_t t;
        Q[i] = q;
        for (t = 0; t < ld; t++) {
            uint64_t p = (uint64_t)q * D[t] + carry;
            uint64_t s;
            carry = p >> 32;
            s = (uint64_t)X[i + t] - (uint32_t)p - borrow;
            X[i + t] = (uint32_t)s;
            borrow = (s >> 63) ? 1 : 0;
        }
        for (t = i + ld; t < lx && (carry || borrow); t++) {
            uint64_t s = (uint64_t)X[t] - carry - borrow;
            X[t] = (uint32_t)s;
            carry = 0;
            borrow = (s >> 63) ? 1 : 0;
        }
    }
    while (qlen > 0 && Q[qlen - 1] == 0) qlen--;

    /* Q = |numerator|, odd; subtract 1 then divide by 2^n */
    if (qlen > 0) Q[0] -= 1;
    ls = (size_t)n / 32;
    bs = (size_t)n % 32;
    for (i = 0; i + ls < qlen; i++) {
        uint64_t lo = Q[i + ls];
        uint64_t hi = (i + ls + 1 < qlen) ? Q[i + ls + 1] : 0;
        Q[i] = (uint32_t)(((hi << 32) | lo) >> bs);
    }
    rl = qlen > ls ? qlen - ls : 0;
    while (rl > 0 && Q[rl - 1] == 0) rl--;

    r = 0;
    for (i = rl; i-- > 0;) {
        r = r * 65536 + (seq_t)(int)(Q[i] >> 16);
        r = r * 65536 + (seq_t)(int)(Q[i] & 0xFFFFu);
    }
    free(X);
    free(D);
    free(Q);
    return r;
}
