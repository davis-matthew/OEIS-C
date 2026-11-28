/*
 * A192675  Floor-Sqrt transform of large Fine numbers (A000957).
 * https://oeis.org/A192675
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = floor(sqrt(Fine(n))), where Fine(0) = 0, Fine(1) = 1,
 *            Fine(k+1) = (Catalan(k) - Fine(k))/2, Catalan(k+1) =
 *            Catalan(k)*(4k+2)/(k+2). Fine(n) is computed in multi-limb
 *            integers so that it may exceed seq_t; the square root is taken
 *            digit by digit on those limbs
 * Range:     u8 n <= 12, u16 n <= 21, u32 n <= 37, u64 n <= 39, u128 n <= 39,
 *            big any n
 * Validated: partial, pass, 40 terms through n = 39 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>

static void A192675_mul_small(uint32_t *x, size_t L, uint32_t m) {
    uint64_t c = 0;
    size_t i;
    for (i = 0; i < L; i++) {
        uint64_t t = (uint64_t)x[i] * m + c;
        x[i] = (uint32_t)t;
        c = t >> 32;
    }
}

static void A192675_div_small(uint32_t *x, size_t L, uint32_t d) {
    uint64_t r = 0;
    size_t i = L;
    while (i > 0) {
        uint64_t t;
        i--;
        t = (r << 32) | x[i];
        x[i] = (uint32_t)(t / d);
        r = t % d;
    }
}

/* x = (c - x) / 2, assuming c >= x */
static void A192675_rsub_half(uint32_t *x, const uint32_t *c, size_t L) {
    int64_t br = 0;
    size_t i;
    for (i = 0; i < L; i++) {
        int64_t t = (int64_t)c[i] - (int64_t)x[i] - br;
        if (t < 0) { t += ((int64_t)1 << 32); br = 1; } else br = 0;
        x[i] = (uint32_t)t;
    }
    for (i = 0; i < L; i++) {
        uint32_t hi = (i + 1 < L) ? x[i + 1] : 0;
        x[i] = (x[i] >> 1) | (hi << 31);
    }
}

static int A192675_cmp(const uint32_t *x, const uint32_t *y, size_t L) {
    size_t i = L;
    while (i > 0) {
        i--;
        if (x[i] != y[i]) return x[i] > y[i] ? 1 : -1;
    }
    return 0;
}

static void A192675_sub(uint32_t *x, const uint32_t *y, size_t L) {
    int64_t br = 0;
    size_t i;
    for (i = 0; i < L; i++) {
        int64_t t = (int64_t)x[i] - (int64_t)y[i] - br;
        if (t < 0) { t += ((int64_t)1 << 32); br = 1; } else br = 0;
        x[i] = (uint32_t)t;
    }
}

/* x = (x << s) | low, s in {1,2} */
static void A192675_shl_or(uint32_t *x, size_t L, unsigned s, uint32_t low) {
    uint32_t carry = low;
    size_t i;
    for (i = 0; i < L; i++) {
        uint32_t nc = x[i] >> (32 - s);
        x[i] = (x[i] << s) | carry;
        carry = nc;
    }
}

seq_t a(idx_t n) {
    size_t L, R, i;
    uint32_t *f, *c, *rem, *root, *trial;
    idx_t k;
    seq_t v = 0;
    long long bit;

    if (n == 0) return 0;
    L = (size_t)((2 * (uint64_t)n + 64) / 32 + 2);
    f = (uint32_t *)calloc(L, sizeof(uint32_t));
    c = (uint32_t *)calloc(L, sizeof(uint32_t));
    f[0] = 1;
    c[0] = 1;
    for (k = 1; k < n; k++) {
        A192675_rsub_half(f, c, L);
        A192675_mul_small(c, L, (uint32_t)(4 * k + 2));
        A192675_div_small(c, L, (uint32_t)(k + 2));
    }

    R = L + 1;
    rem = (uint32_t *)calloc(R, sizeof(uint32_t));
    root = (uint32_t *)calloc(R, sizeof(uint32_t));
    trial = (uint32_t *)calloc(R, sizeof(uint32_t));
    for (bit = (long long)(32 * L) - 2; bit >= 0; bit -= 2) {
        uint32_t two = (f[bit / 32] >> (bit % 32)) & 3u;
        A192675_shl_or(rem, R, 2, two);
        for (i = 0; i < R; i++) trial[i] = root[i];
        A192675_shl_or(trial, R, 2, 1u);
        if (A192675_cmp(rem, trial, R) >= 0) {
            A192675_sub(rem, trial, R);
            A192675_shl_or(root, R, 1, 1u);
        } else {
            A192675_shl_or(root, R, 1, 0u);
        }
    }

    i = R;
    while (i > 0) {
        i--;
        v = v * 65536;
        v = v * 65536;
        v += (seq_t)root[i];
    }

    free(f); free(c); free(rem); free(root); free(trial);
    return v;
}
