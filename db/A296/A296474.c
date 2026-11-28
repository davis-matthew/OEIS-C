/*
 * A296474  Decimal expansion of limiting power-ratio for A295948; see
 *          Comments.
 * https://oeis.org/A296474
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy, cons
 * Formula:   a(n) = n-th decimal digit of L = (4 + 3x + sum_{k>=2} b(k)
 *            x^(k-1))/sqrt(5), x = 1/phi, the limit of A295948(n)/phi^n,
 *            where A295948(n) = A295948(n-1) + A295948(n-2) + b(n), a(0)=3,
 *            a(1)=4, b(2)=5, b(n) = least positive integer not in A295948.
 *            The series is summed in fixed point, using y(j) = x^j...
 * Range:     u8 n <= 86, u16 n <= 86, u32 n <= 86, u64 n <= 86, u128 n <= 86,
 *            big any n
 * Validated: partial, pass, 86 terms through n = 86 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define A296474_BASE 1000000000u

static void A296474_mul_small(uint32_t *x, size_t L, uint32_t m) {
    uint64_t carry = 0;
    for (size_t i = 0; i < L; i++) {
        uint64_t v = (uint64_t)x[i] * m + carry;
        x[i] = (uint32_t)(v % A296474_BASE);
        carry = v / A296474_BASE;
    }
}

static void A296474_add_small(uint32_t *x, size_t L, uint32_t v) {
    uint64_t carry = v;
    for (size_t i = 0; i < L && carry; i++) {
        uint64_t s = (uint64_t)x[i] + carry;
        x[i] = (uint32_t)(s % A296474_BASE);
        carry = s / A296474_BASE;
    }
}

static void A296474_sub(uint32_t *a, const uint32_t *b, size_t L) {
    int64_t borrow = 0;
    for (size_t i = 0; i < L; i++) {
        int64_t v = (int64_t)a[i] - (int64_t)b[i] - borrow;
        if (v < 0) { v += A296474_BASE; borrow = 1; } else borrow = 0;
        a[i] = (uint32_t)v;
    }
}

static int A296474_cmp(const uint32_t *a, const uint32_t *b, size_t L) {
    for (size_t i = L; i > 0; i--) {
        if (a[i - 1] < b[i - 1]) return -1;
        if (a[i - 1] > b[i - 1]) return 1;
    }
    return 0;
}

/* r += y * m */
static void A296474_add_mul(uint32_t *r, const uint32_t *y, size_t L, uint32_t m) {
    uint64_t carry = 0;
    for (size_t i = 0; i < L; i++) {
        uint64_t v = (uint64_t)r[i] + (uint64_t)y[i] * m + carry;
        r[i] = (uint32_t)(v % A296474_BASE);
        carry = v / A296474_BASE;
    }
}

static void A296474_div_small(uint32_t *x, size_t L, uint32_t d) {
    uint64_t rem = 0;
    for (size_t i = L; i > 0; i--) {
        uint64_t v = rem * A296474_BASE + x[i - 1];
        x[i - 1] = (uint32_t)(v / d);
        rem = v % d;
    }
}

/* digits of phi = 1.618..., M digits in total */
static uint8_t *A296474_phi(size_t M) {
    size_t L = M / 9 + 4;
    uint32_t *p = (uint32_t *)calloc(L, sizeof(uint32_t));
    uint32_t *r = (uint32_t *)calloc(L, sizeof(uint32_t));
    uint32_t *d = (uint32_t *)calloc(L, sizeof(uint32_t));
    uint32_t *t = (uint32_t *)calloc(L, sizeof(uint32_t));
    uint8_t *s = (uint8_t *)malloc(M);
    uint8_t *out = (uint8_t *)malloc(M);

    for (size_t i = 0; i < M; i++) {
        A296474_mul_small(r, L, 100);
        A296474_add_small(r, L, i == 0 ? 5 : 0);
        memcpy(d, p, L * sizeof(uint32_t));
        A296474_mul_small(d, L, 20);
        uint32_t lo = 0, hi = 9;
        while (lo < hi) {
            uint32_t mid = (lo + hi + 1) / 2;
            memcpy(t, d, L * sizeof(uint32_t));
            A296474_add_small(t, L, mid);
            A296474_mul_small(t, L, mid);
            if (A296474_cmp(t, r, L) <= 0) lo = mid; else hi = mid - 1;
        }
        memcpy(t, d, L * sizeof(uint32_t));
        A296474_add_small(t, L, lo);
        A296474_mul_small(t, L, lo);
        A296474_sub(r, t, L);
        A296474_mul_small(p, L, 10);
        A296474_add_small(p, L, lo);
        s[i] = (uint8_t)lo;
    }
    s[0] += 1;
    unsigned rem = 0;
    for (size_t i = 0; i < M; i++) {
        unsigned v = rem * 10 + s[i];
        out[i] = (uint8_t)(v / 2);
        rem = v % 2;
    }
    free(p); free(r); free(d); free(t); free(s);
    return out;
}

static uint8_t *A296474_digits = NULL;
static size_t A296474_have = 0;

static void A296474_compute(size_t Mt) {
    size_t M = Mt + 25;
    size_t P = (size_t)(2.2 * (double)M) + 60;
    size_t F = P / 9 + 2;          /* fractional limbs */
    size_t L = F + 1;              /* limb F is the integer part */
    size_t K = 5 * M + 60;

    /* b(k) for k = 2..K */
    uint64_t *av = (uint64_t *)malloc((K + 1) * sizeof(uint64_t));
    uint64_t *bv = (uint64_t *)malloc((K + 1) * sizeof(uint64_t));
    const uint64_t CAP = (uint64_t)1 << 60;
    av[0] = 3; av[1] = 4;
    bv[0] = 1; bv[1] = 2;
    size_t ptr = 0;
    uint64_t last_b = 5;
    for (size_t k = 2; k <= K; k++) {
        uint64_t b;
        if (k == 2) b = 5;
        else {
            uint64_t c = last_b + 1;
            while (1) {
                while (ptr < k && av[ptr] < c) ptr++;
                if (ptr < k && av[ptr] == c) c++;
                else break;
            }
            b = c;
        }
        last_b = b;
        bv[k] = b;
        uint64_t s = av[k - 1] + av[k - 2] + b;
        if (s > CAP) s = CAP;
        av[k] = s;
    }

    /* phi in fixed point */
    uint8_t *ph = A296474_phi(9 * F + 1);
    uint32_t *y0 = (uint32_t *)calloc(L, sizeof(uint32_t));
    uint32_t *y1 = (uint32_t *)calloc(L, sizeof(uint32_t));
    uint32_t *y2 = (uint32_t *)calloc(L, sizeof(uint32_t));
    uint32_t *tot = (uint32_t *)calloc(L, sizeof(uint32_t));
    y0[F] = 1;
    {
        size_t pos = 1;
        for (size_t li = F; li > 0; li--) {
            uint32_t v = 0;
            for (int j = 0; j < 9; j++) v = v * 10 + ph[pos++];
            y0[li - 1] = v;
        }
    }
    free(ph);
    A296474_mul_small(y0, L, 2);
    y0[F] -= 1;                    /* sqrt(5) */
    A296474_div_small(y0, L, 5);   /* 1/sqrt(5) */
    memcpy(y1, y0, L * sizeof(uint32_t));
    A296474_div_small(y1, L, 2);
    {
        uint32_t *h = (uint32_t *)calloc(L, sizeof(uint32_t));
        h[F - 1] = 500000000u;
        A296474_sub(h, y1, L);
        memcpy(y1, h, L * sizeof(uint32_t));
        free(h);
    }

    A296474_add_mul(tot, y0, L, 4);
    A296474_add_mul(tot, y1, L, 3);
    uint32_t *ya = y0, *yb = y1, *yc = y2;
    for (size_t k = 2; k <= K; k++) {
        A296474_add_mul(tot, yb, L, (uint32_t)bv[k]);
        memcpy(yc, ya, L * sizeof(uint32_t));
        A296474_sub(yc, yb, L);
        uint32_t *tmp = ya; ya = yb; yb = yc; yc = tmp;
    }

    uint8_t *out = (uint8_t *)malloc(Mt);
    static const uint32_t p10[9] = {1, 10, 100, 1000, 10000, 100000, 1000000, 10000000, 100000000};
    out[0] = (uint8_t)(tot[F] % 10);
    for (size_t n = 2; n <= Mt; n++) {
        size_t t2 = n - 1;
        size_t li = F - 1 - (t2 - 1) / 9;
        size_t pos = (t2 - 1) % 9;
        out[n - 1] = (uint8_t)((tot[li] / p10[8 - pos]) % 10);
    }

    free(av); free(bv); free(y0); free(y1); free(y2); free(tot);
    free(A296474_digits);
    A296474_digits = out;
    A296474_have = Mt;
}

seq_t a(idx_t n) {
    if (n == 0) return 0;
    if ((size_t)n > A296474_have) {
        size_t Mt = A296474_have * 2;
        if (Mt < (size_t)n + 30) Mt = (size_t)n + 30;
        if (Mt < 100) Mt = 100;
        A296474_compute(Mt);
    }
    return (seq_t)A296474_digits[n - 1];
}
