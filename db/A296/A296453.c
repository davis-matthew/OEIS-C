/*
 * A296453  Decimal expansion of limiting power-ratio for A296251; see
 *          Comments.
 * https://oeis.org/A296453
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn, easy, cons
 * Formula:   a(n) = n-th digit (counting the tens digit as n=2) of
 *            lim_{k->oo} A296251(k)/phi^k, phi = (1+sqrt(5))/2. Since phi^k =
 *            sqrt(5)*F(k) + (-1/phi)^k, the code takes the exact big-integer
 *            quotient A296251(N)/(5*F(N)) for a large N and multiplies it by
 *            sqrt(5), whose digits are computed exactly. Here A...
 * Range:     u8 n <= 87, u16 n <= 87, u32 n <= 87, u64 n <= 87, u128 n <= 87,
 *            big any n
 * Validated: partial, pass, 86 terms through n = 87 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define A296453_BASE 1000000000u

static int A296453_cmp(const uint32_t *a, const uint32_t *b, size_t L) {
    for (size_t i = L; i > 0; i--) {
        if (a[i - 1] < b[i - 1]) return -1;
        if (a[i - 1] > b[i - 1]) return 1;
    }
    return 0;
}

static void A296453_mul_small(uint32_t *x, size_t L, uint32_t m) {
    uint64_t carry = 0;
    for (size_t i = 0; i < L; i++) {
        uint64_t v = (uint64_t)x[i] * m + carry;
        x[i] = (uint32_t)(v % A296453_BASE);
        carry = v / A296453_BASE;
    }
}

static void A296453_add_small(uint32_t *x, size_t L, uint64_t v) {
    uint64_t carry = v;
    for (size_t i = 0; i < L && carry; i++) {
        uint64_t s = (uint64_t)x[i] + carry;
        x[i] = (uint32_t)(s % A296453_BASE);
        carry = s / A296453_BASE;
    }
}

static void A296453_sub(uint32_t *a, const uint32_t *b, size_t L) {
    int64_t borrow = 0;
    for (size_t i = 0; i < L; i++) {
        int64_t v = (int64_t)a[i] - (int64_t)b[i] - borrow;
        if (v < 0) { v += A296453_BASE; borrow = 1; } else borrow = 0;
        a[i] = (uint32_t)v;
    }
}

static void A296453_add(uint32_t *d, const uint32_t *x, const uint32_t *y, size_t L) {
    uint32_t c = 0;
    for (size_t i = 0; i < L; i++) {
        uint32_t s = x[i] + y[i] + c;
        if (s >= A296453_BASE) { s -= A296453_BASE; c = 1; } else c = 0;
        d[i] = s;
    }
}

/* digits of sqrt(5): s[0..M-1] = 2,2,3,6,... */
static uint8_t *A296453_sqrt5(size_t M) {
    size_t L = M / 9 + 4;
    uint32_t *p = (uint32_t *)calloc(L, sizeof(uint32_t));
    uint32_t *r = (uint32_t *)calloc(L, sizeof(uint32_t));
    uint32_t *d = (uint32_t *)calloc(L, sizeof(uint32_t));
    uint32_t *t = (uint32_t *)calloc(L, sizeof(uint32_t));
    uint8_t *s = (uint8_t *)malloc(M);
    for (size_t i = 0; i < M; i++) {
        A296453_mul_small(r, L, 100);
        A296453_add_small(r, L, i == 0 ? 5 : 0);
        memcpy(d, p, L * sizeof(uint32_t));
        A296453_mul_small(d, L, 20);
        uint32_t lo = 0, hi = 9;
        while (lo < hi) {
            uint32_t mid = (lo + hi + 1) / 2;
            memcpy(t, d, L * sizeof(uint32_t));
            A296453_add_small(t, L, mid);
            A296453_mul_small(t, L, mid);
            if (A296453_cmp(t, r, L) <= 0) lo = mid; else hi = mid - 1;
        }
        memcpy(t, d, L * sizeof(uint32_t));
        A296453_add_small(t, L, lo);
        A296453_mul_small(t, L, lo);
        A296453_sub(r, t, L);
        A296453_mul_small(p, L, 10);
        A296453_add_small(p, L, lo);
        s[i] = (uint8_t)lo;
    }
    free(p); free(r); free(d); free(t);
    return s;
}

static uint8_t *A296453_out = NULL;
static size_t A296453_have = 0;

static void A296453_compute(size_t T) {
    const size_t G = 30;
    size_t m = T + G;
    size_t N = 5 * (T + G + 12);
    size_t L = N / 40 + 8;
    const uint64_t LIM = (uint64_t)1 << 62;

    /* b sequence: complement of A296251 */
    uint64_t *b = (uint64_t *)malloc((N + 2) * sizeof(uint64_t));
    uint64_t sa[128];
    size_t nsa = 2;
    sa[0] = 1; sa[1] = 2;
    b[0] = 3; b[1] = 4;
    uint64_t a1 = 2, a2 = 1, cand = 4;
    for (size_t idx = 2; idx < N; idx++) {
        uint64_t an;
        if (a1 >= LIM || a2 >= LIM) an = LIM;
        else an = a1 + a2 + b[idx - 1] * b[idx - 1];
        if (an < LIM && nsa < 128) sa[nsa++] = an; else an = LIM;
        a2 = a1; a1 = an;
        cand++;
        for (;;) {
            int hit = 0;
            for (size_t j = 0; j < nsa; j++) if (sa[j] == cand) { hit = 1; break; }
            if (!hit) break;
            cand++;
        }
        b[idx] = cand;
    }

    /* exact A296251(N) and Fibonacci(N) */
    uint32_t *A[3], *Fb[3];
    for (int i = 0; i < 3; i++) {
        A[i] = (uint32_t *)calloc(L, sizeof(uint32_t));
        Fb[i] = (uint32_t *)calloc(L, sizeof(uint32_t));
    }
    A[0][0] = 1; A[1][0] = 2;
    Fb[0][0] = 0; Fb[1][0] = 1;
    for (size_t k = 2; k <= N; k++) {
        A296453_add(A[k % 3], A[(k - 1) % 3], A[(k - 2) % 3], L);
        A296453_add_small(A[k % 3], L, b[k - 1] * b[k - 1]);
        A296453_add(Fb[k % 3], Fb[(k - 1) % 3], Fb[(k - 2) % 3], L);
    }
    uint32_t *r = (uint32_t *)malloc(L * sizeof(uint32_t));
    memcpy(r, A[N % 3], L * sizeof(uint32_t));
    uint32_t *F = Fb[N % 3];
    /* phi^N ~ sqrt5 * F(N), so A/phi^N = sqrt5 * A / (5 F) */
    A296453_mul_small(F, L, 5);

    /* R = A(N)/(5 F(N)) with m fractional digits */
    size_t n1 = m + 2;
    uint8_t *rd = (uint8_t *)calloc(n1, 1);
    unsigned q = 0;
    while (q < 99 && A296453_cmp(r, F, L) >= 0) { A296453_sub(r, F, L); q++; }
    rd[0] = (uint8_t)(q / 10);
    rd[1] = (uint8_t)(q % 10);
    for (size_t i = 0; i < m; i++) {
        A296453_mul_small(r, L, 10);
        unsigned d = 0;
        while (d < 9 && A296453_cmp(r, F, L) >= 0) { A296453_sub(r, F, L); d++; }
        rd[2 + i] = (uint8_t)d;
    }

    /* limit = sqrt(5) * R */
    size_t M = m;
    uint8_t *s = A296453_sqrt5(M);
    size_t tot = n1 + M;
    uint64_t *conv = (uint64_t *)calloc(tot, sizeof(uint64_t));
    for (size_t i = 0; i < n1; i++) {
        if (!rd[i]) continue;
        for (size_t j = 0; j < M; j++) conv[i + j + 1] += (uint64_t)rd[i] * s[j];
    }
    uint8_t *out = (uint8_t *)malloc(tot);
    uint64_t carry = 0;
    for (size_t i = tot; i > 0; i--) {
        uint64_t v = conv[i - 1] + carry;
        out[i - 1] = (uint8_t)(v % 10);
        carry = v / 10;
    }

    for (int i = 0; i < 3; i++) { free(A[i]); free(Fb[i]); }
    free(b); free(r); free(rd); free(s); free(conv);
    free(A296453_out);
    A296453_out = out;
    A296453_have = T;
}

seq_t a(idx_t n) {
    if (n < 2) return 0;
    if ((size_t)n + 5 > A296453_have) {
        size_t T = A296453_have * 2;
        if (T < (size_t)n * 2) T = (size_t)n * 2;
        if (T < 64) T = 64;
        A296453_compute(T);
    }
    return (seq_t)A296453_out[(size_t)n - 1];
}
