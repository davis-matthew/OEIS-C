/*
 * A397150  Number of decimal places which are known after using n terms of
 *          A072193 and treating them as the coefficients of a continued
 *          fraction.
 * https://oeis.org/A397150
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = number of leading decimal digits (counting the integer
 *            digit 0) on which c(n)=[0;t1..tn] and [0;t1..tn,1] agree, where
 *            t_k = A072193(k); a(0)=0. Computed by exact big-integer
 *            convergents and simultaneous long division
 * Range:     u8 n <= 294, u16 n <= 5107, u32 n <= 5107, u64 n <= 5107,
 *            u128 n <= 5107, big any n
 * Validated: full, pass, 5108 terms through n = 5107 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

static uint32_t *A397150_terms = NULL;
static size_t A397150_len = 0, A397150_cap = 0;
static uint64_t A397150_p = 1, A397150_q = 2;

static void A397150_gen(size_t n)
{
    while (A397150_len < n) {
        uint64_t x = A397150_q, y = A397150_p;
        while (y != 0) {
            if (A397150_len == A397150_cap) {
                size_t nc = A397150_cap ? A397150_cap * 2 : 256;
                uint32_t *t = (uint32_t *)realloc(A397150_terms, nc * sizeof(uint32_t));
                if (!t) abort();
                A397150_terms = t;
                A397150_cap = nc;
            }
            A397150_terms[A397150_len++] = (uint32_t)(x / y);
            uint64_t r = x % y;
            x = y;
            y = r;
        }
        A397150_p++;
        if (A397150_p == A397150_q) { A397150_q++; A397150_p = 1; }
    }
}

/* out = t*a + b */
static void A397150_step(uint32_t *out, const uint32_t *a, uint32_t t, const uint32_t *b, size_t L)
{
    uint64_t carry = 0;
    for (size_t i = 0; i < L; i++) {
        uint64_t v = (uint64_t)a[i] * t + b[i] + carry;
        out[i] = (uint32_t)v;
        carry = v >> 32;
    }
}

static void A397150_add(uint32_t *out, const uint32_t *a, const uint32_t *b, size_t L)
{
    uint64_t carry = 0;
    for (size_t i = 0; i < L; i++) {
        uint64_t v = (uint64_t)a[i] + b[i] + carry;
        out[i] = (uint32_t)v;
        carry = v >> 32;
    }
}

static int A397150_cmp(const uint32_t *a, const uint32_t *b, size_t L)
{
    for (size_t i = L; i-- > 0;) {
        if (a[i] != b[i]) return a[i] > b[i] ? 1 : -1;
    }
    return 0;
}

static void A397150_sub(uint32_t *a, const uint32_t *b, size_t L)
{
    int64_t borrow = 0;
    for (size_t i = 0; i < L; i++) {
        int64_t v = (int64_t)a[i] - b[i] - borrow;
        if (v < 0) { v += ((int64_t)1 << 32); borrow = 1; } else borrow = 0;
        a[i] = (uint32_t)v;
    }
}

static void A397150_mul10(uint32_t *a, size_t L)
{
    uint64_t carry = 0;
    for (size_t i = 0; i < L; i++) {
        uint64_t v = (uint64_t)a[i] * 10 + carry;
        a[i] = (uint32_t)v;
        carry = v >> 32;
    }
}

static int A397150_digit(uint32_t *r, const uint32_t *den, size_t L)
{
    A397150_mul10(r, L);
    int d = 0;
    while (A397150_cmp(r, den, L) >= 0) { A397150_sub(r, den, L); d++; }
    return d;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    size_t N = (size_t)n;
    A397150_gen(N);

    size_t bits = 64;
    for (size_t i = 0; i < N; i++) {
        uint32_t v = A397150_terms[i] + 1;
        while (v) { bits++; v >>= 1; }
    }
    size_t L = bits / 32 + 3;

    uint32_t *buf = (uint32_t *)calloc(L * 10, sizeof(uint32_t));
    if (!buf) abort();
    uint32_t *pm2 = buf, *pm1 = buf + L, *qm2 = buf + 2 * L, *qm1 = buf + 3 * L;
    uint32_t *tp = buf + 4 * L, *tq = buf + 5 * L;
    uint32_t *r1 = buf + 6 * L, *d1 = buf + 7 * L, *r2 = buf + 8 * L, *d2 = buf + 9 * L;

    /* p_{-1}=1, p_0=0 ; q_{-1}=0, q_0=1 ; pm2 = p_{k-2}, pm1 = p_{k-1} */
    pm2[0] = 1; pm1[0] = 0;
    qm2[0] = 0; qm1[0] = 1;
    for (size_t k = 0; k < N; k++) {
        uint32_t t = A397150_terms[k];
        A397150_step(tp, pm1, t, pm2, L);
        A397150_step(tq, qm1, t, qm2, L);
        uint32_t *x;
        x = pm2; pm2 = pm1; pm1 = tp; tp = x;
        x = qm2; qm2 = qm1; qm1 = tq; tq = x;
    }
    /* pm1/qm1 = p_n/q_n ; pm2/qm2 = p_{n-1}/q_{n-1} */
    for (size_t i = 0; i < L; i++) { r1[i] = pm1[i]; d1[i] = qm1[i]; }
    A397150_add(r2, pm1, pm2, L);
    A397150_add(d2, qm1, qm2, L);

    size_t count = 1; /* integer digit 0 agrees */
    for (;;) {
        int e1 = A397150_digit(r1, d1, L);
        int e2 = A397150_digit(r2, d2, L);
        if (e1 != e2) break;
        count++;
    }
    free(buf);
    return (seq_t)count;
}
