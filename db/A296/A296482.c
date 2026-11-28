/*
 * A296482  Decimal expansion of limiting power-ratio for A295952; see
 *          Comments.
 * https://oeis.org/A296482
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy, cons
 * Formula:   c = lim a(n)/phi^n with a = A295952 (a(n)=a(n-1)+a(n-2)+b(n),
 *            a(0)=1, a(1)=5, b(0..2)=2,3,4, a and b complementary); c =
 *            ((9+sqrt5)/2 + sum_{k>=2} b(k)/phi^(k-1))/sqrt(5), computed
 *            exactly in Z[phi] with big integers; a(n) = n-th digit of c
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

static void c296482_add(uint32_t *x, const uint32_t *y, size_t L) {
    uint64_t c = 0;
    for (size_t i = 0; i < L; i++) {
        uint64_t s = (uint64_t)x[i] + y[i] + c;
        x[i] = (uint32_t)s; c = s >> 32;
    }
}
static void c296482_sub(uint32_t *x, const uint32_t *y, size_t L) {
    int64_t br = 0;
    for (size_t i = 0; i < L; i++) {
        int64_t v = (int64_t)x[i] - (int64_t)y[i] - br;
        if (v < 0) { v += ((int64_t)1 << 32); br = 1; } else br = 0;
        x[i] = (uint32_t)v;
    }
}
static void c296482_add_small(uint32_t *x, size_t L, uint64_t v) {
    uint64_t c = v;
    for (size_t i = 0; i < L && c; i++) {
        uint64_t s = (uint64_t)x[i] + (c & 0xFFFFFFFFu);
        c = (c >> 32) + (s >> 32);
        x[i] = (uint32_t)s;
    }
}
static void c296482_mul_small(uint32_t *x, size_t L, uint32_t m) {
    uint64_t c = 0;
    for (size_t i = 0; i < L; i++) {
        uint64_t v = (uint64_t)x[i] * m + c;
        x[i] = (uint32_t)v; c = v >> 32;
    }
}
static int c296482_cmp(const uint32_t *a, const uint32_t *b, size_t L) {
    for (size_t i = L; i > 0; i--) {
        if (a[i - 1] < b[i - 1]) return -1;
        if (a[i - 1] > b[i - 1]) return 1;
    }
    return 0;
}
static int c296482_zero(const uint32_t *a, size_t L) {
    for (size_t i = 0; i < L; i++) if (a[i]) return 0;
    return 1;
}
static void c296482_shr(uint32_t *x, size_t L, unsigned s) { /* s < 32 */
    for (size_t i = 0; i < L; i++) {
        uint32_t hi = (i + 1 < L) ? x[i + 1] : 0;
        x[i] = (x[i] >> s) | (hi << (32 - s));
    }
}
static void c296482_setbit(uint32_t *x, size_t pos) {
    x[pos / 32] |= (uint32_t)1 << (pos % 32);
}
static unsigned c296482_bits_at(const uint32_t *x, size_t L, size_t k) {
    size_t li = k / 32; unsigned b = (unsigned)(k % 32);
    uint64_t v = x[li];
    if (li + 1 < L) v |= (uint64_t)x[li + 1] << 32;
    return (unsigned)((v >> b) & 0xFF);
}
static void c296482_clear_above(uint32_t *x, size_t L, size_t k) {
    size_t li = k / 32; unsigned b = (unsigned)(k % 32);
    x[li] &= (b == 0) ? 0u : (((uint32_t)1 << b) - 1);
    for (size_t i = li + 1; i < L; i++) x[i] = 0;
}

static uint8_t *c296482_dig = NULL;
static size_t c296482_have = 0;

static void c296482_compute(size_t M) {
    size_t Dg = M + 30;
    size_t K = 5 * Dg + 60;
    size_t yb = K * 7 / 10 + 100;
    size_t k = yb + (Dg * 34) / 10 + 64;
    size_t W = (yb + k + 64) / 32 + 2;
    size_t W2 = (2 * k + 8) / 32 + 2;
    size_t i;

    /* small integers: a-values and b-values */
    uint64_t *b = (uint64_t *)calloc(K + 2, sizeof(uint64_t));
    uint64_t av[200];
    size_t na = 2;
    int adone = 0;
    av[0] = 1; av[1] = 5;
    b[0] = 2; b[1] = 3; b[2] = 4;
    {
        uint64_t cand = 5;
        uint64_t lim = (uint64_t)1 << 60;
        for (size_t n = 2; n <= K; n++) {
            if (n >= 3) {
                for (;;) {
                    int in = 0;
                    for (size_t j = 0; j < na; j++) if (av[j] == cand) { in = 1; break; }
                    if (!in) break;
                    cand++;
                }
                b[n] = cand++;
            }
            if (!adone && na < 200) {
                uint64_t nv = av[na - 1] + av[na - 2] + b[n];
                if (nv >= lim) adone = 1;
                else av[na++] = nv;
            }
        }
    }

    uint32_t *x = (uint32_t *)calloc(W, 4);
    uint32_t *y = (uint32_t *)calloc(W, 4);
    uint32_t *t = (uint32_t *)calloc(W, 4);
    for (size_t kk = K; kk >= 2; kk--) {
        c296482_add_small(x, W, b[kk]);
        memcpy(t, y, W * 4);
        c296482_sub(t, x, W);
        memcpy(y, x, W * 4);
        memcpy(x, t, W * 4);
    }

    /* E = 9 + 2x + y */
    uint32_t *E = (uint32_t *)calloc(W, 4);
    c296482_add(E, x, W);
    c296482_add(E, x, W);
    c296482_add(E, y, W);
    c296482_add_small(E, W, 9);

    /* s = floor(sqrt(5 * 4^k)) */
    uint32_t *num = (uint32_t *)calloc(W2, 4);
    uint32_t *res = (uint32_t *)calloc(W2, 4);
    uint32_t *bit = (uint32_t *)calloc(W2, 4);
    uint32_t *tmp = (uint32_t *)calloc(W2, 4);
    c296482_setbit(num, 2 * k);
    c296482_setbit(num, 2 * k + 2);
    c296482_setbit(bit, 2 * k + 2);
    while (!c296482_zero(bit, W2)) {
        memcpy(tmp, res, W2 * 4);
        c296482_add(tmp, bit, W2);
        if (c296482_cmp(num, tmp, W2) >= 0) {
            c296482_sub(num, tmp, W2);
            c296482_shr(res, W2, 1);
            c296482_add(res, bit, W2);
        } else {
            c296482_shr(res, W2, 1);
        }
        c296482_shr(bit, W2, 2);
    }
    uint32_t *s = (uint32_t *)calloc(W, 4);
    for (i = 0; i < W && i < W2; i++) s[i] = res[i];

    /* Z = E * s mod 2^(32W) */
    uint32_t *Z = (uint32_t *)calloc(W, 4);
    for (i = 0; i < W; i++) {
        if (E[i] == 0) continue;
        uint64_t carry = 0;
        for (size_t j = 0; i + j < W; j++) {
            uint64_t cur = (uint64_t)Z[i + j] + (uint64_t)E[i] * s[j] + carry;
            Z[i + j] = (uint32_t)cur; carry = cur >> 32;
        }
    }

    /* u = 5*(1+y) << k */
    c296482_add_small(y, W, 1);
    c296482_mul_small(y, W, 5);
    {
        size_t ls = k / 32; unsigned bs = (unsigned)(k % 32);
        memset(t, 0, W * 4);
        for (i = W; i > 0; i--) {
            size_t d = i - 1;
            if (d < ls) break;
            size_t src = d - ls;
            uint64_t v = (uint64_t)y[src] << bs;
            uint32_t lo = (uint32_t)v;
            uint32_t carry_hi = (uint32_t)(v >> 32);
            t[d] |= lo;
            if (d + 1 < W) t[d + 1] |= carry_hi;
        }
    }
    c296482_add(Z, t, W);

    /* Q = Z / 10 */
    {
        uint64_t rem = 0;
        for (i = W; i > 0; i--) {
            uint64_t cur = (rem << 32) | Z[i - 1];
            Z[i - 1] = (uint32_t)(cur / 10);
            rem = cur % 10;
        }
    }

    uint8_t *out = (uint8_t *)malloc(M);
    for (size_t d = 0; d < M; d++) {
        if (d > 0) c296482_mul_small(Z, W, 10);
        out[d] = (uint8_t)c296482_bits_at(Z, W, k);
        c296482_clear_above(Z, W, k);
    }

    free(b); free(x); free(y); free(t); free(E);
    free(num); free(res); free(bit); free(tmp); free(s); free(Z);
    free(c296482_dig);
    c296482_dig = out;
    c296482_have = M;
}

seq_t a(idx_t n) {
    if (n == 0) return 0;
    if ((size_t)n > c296482_have) {
        size_t M = c296482_have * 2;
        if (M < (size_t)n + 10) M = (size_t)n + 10;
        if (M < 64) M = 64;
        c296482_compute(M);
    }
    return (seq_t)c296482_dig[n - 1];
}
