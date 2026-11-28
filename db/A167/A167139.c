/*
 * A167139  G.f.: Sum_{n>=0} A005649(n)^2 * log(1+x)^n/n! where 1/(1-x)^2 =
 *          Sum_{n>=0} A005649(n)*log(1+x)^n/n!.
 * https://oeis.org/A167139
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (1/n!)*Sum_{k=0..n} Stirling1(n,k)*A005649(k)^2, with
 *            A005649(k) = Sum_{j=0..k} (j+1)*j!*Stirling2(k,j). Computed
 *            exactly in a private two's-complement multi-limb integer, then
 *            converted to seq_t
 * Range:     u8 n <= 2, u16 n <= 5, u32 n <= 8, u64 n <= 15, u128 n <= 16,
 *            big any n
 * Validated: partial, pass, 17 terms through n = 16 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <string.h>

typedef uint32_t bn_u32;

static void bn_add(bn_u32 *r, const bn_u32 *x, const bn_u32 *y, int L) {
    uint64_t c = 0;
    for (int i = 0; i < L; i++) {
        uint64_t s = (uint64_t)x[i] + y[i] + c;
        r[i] = (bn_u32)s;
        c = s >> 32;
    }
}

static void bn_sub(bn_u32 *r, const bn_u32 *x, const bn_u32 *y, int L) {
    int64_t br = 0;
    for (int i = 0; i < L; i++) {
        int64_t s = (int64_t)x[i] - (int64_t)y[i] - br;
        if (s < 0) { s += ((int64_t)1 << 32); br = 1; } else br = 0;
        r[i] = (bn_u32)s;
    }
}

static void bn_mul_small(bn_u32 *r, const bn_u32 *x, bn_u32 k, int L) {
    uint64_t c = 0;
    for (int i = 0; i < L; i++) {
        uint64_t p = (uint64_t)x[i] * k + c;
        r[i] = (bn_u32)p;
        c = p >> 32;
    }
}

static void bn_mul(bn_u32 *r, const bn_u32 *x, const bn_u32 *y, int L, bn_u32 *tmp) {
    memset(tmp, 0, (size_t)L * sizeof(bn_u32));
    for (int i = 0; i < L; i++) {
        if (x[i] == 0) continue;
        uint64_t c = 0;
        for (int j = 0; i + j < L; j++) {
            uint64_t p = (uint64_t)x[i] * y[j] + tmp[i + j] + c;
            tmp[i + j] = (bn_u32)p;
            c = p >> 32;
        }
    }
    memcpy(r, tmp, (size_t)L * sizeof(bn_u32));
}

static void bn_div_small(bn_u32 *x, bn_u32 d, int L) {
    uint64_t rem = 0;
    for (int i = L - 1; i >= 0; i--) {
        uint64_t cur = (rem << 32) | x[i];
        x[i] = (bn_u32)(cur / d);
        rem = cur % d;
    }
}

seq_t a(idx_t n) {
    int N = (int)n;
    int nb = 0;
    { int t = N; while (t) { nb++; t >>= 1; } }
    long long bits = 3LL * N * (nb + 1) + 2LL * N + 96;
    int L = (int)(bits / 32) + 2;
    size_t sz = (size_t)L;

    bn_u32 *row = (bn_u32 *)calloc((size_t)(N + 1) * sz, sizeof(bn_u32));
    bn_u32 *E = (bn_u32 *)calloc((size_t)(N + 1) * sz, sizeof(bn_u32));
    bn_u32 *tmp = (bn_u32 *)calloc(sz, sizeof(bn_u32));
    bn_u32 *tmp2 = (bn_u32 *)calloc(sz, sizeof(bn_u32));
    bn_u32 *b = (bn_u32 *)calloc(sz, sizeof(bn_u32));

    row[0] = 1;
    for (int m = 0; m <= N; m++) {
        if (m > 0) {
            for (int k = m; k >= 1; k--) {
                bn_u32 *rk = row + (size_t)k * sz;
                bn_add(tmp, row + (size_t)(k - 1) * sz, rk, L);
                bn_mul_small(rk, tmp, (bn_u32)k, L);
            }
            memset(row, 0, sz * sizeof(bn_u32));
        }
        memset(b, 0, sz * sizeof(bn_u32));
        for (int k = 0; k <= m; k++) {
            bn_mul_small(tmp, row + (size_t)k * sz, (bn_u32)(k + 1), L);
            bn_add(b, b, tmp, L);
        }
        bn_mul(E + (size_t)m * sz, b, b, L, tmp2);
    }

    for (int j = 0; j < N; j++) {
        for (int m = 0; m + j < N; m++) {
            bn_u32 *em = E + (size_t)m * sz;
            bn_mul_small(tmp, em, (bn_u32)j, L);
            bn_sub(em, E + (size_t)(m + 1) * sz, tmp, L);
        }
    }

    for (int d = 2; d <= N; d++) bn_div_small(E, (bn_u32)d, L);

    seq_t r = 0;
    for (int i = L - 1; i >= 0; i--) {
        for (int bit = 31; bit >= 0; bit--) {
            r = r + r + (seq_t)((E[i] >> bit) & 1u);
        }
    }

    free(row); free(E); free(tmp); free(tmp2); free(b);
    return r;
}
