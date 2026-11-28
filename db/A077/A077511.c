/*
 * A077511  Continued fraction expansion of lim n -> infinity
 *          A001699(n)^(1/2^n).
 * https://oeis.org/A077511
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  base, cofr, nonn
 * Formula:   a(n) = n-th term (offset 0) of the continued fraction of L = lim
 *            A001699(n)^(1/2^n) = K^2, where c(0)=0, c(k+1)=c(k)^2+1 and K =
 *            lim c(k)^(1/2^k); A001699(n) = c(n+1) - c(n). Computed by taking
 *            repeated fixed-point square roots of c(d) in big-integer
 *            arithmetic, then running the Euclidean algorit...
 * Range:     u8 n <= 81, u16 n <= 95, u32 n <= 95, u64 n <= 95, u128 n <= 95,
 *            big any n
 * Validated: partial, pass, 96 terms through n = 95 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static int cf_cmp(const uint32_t *a, const uint32_t *b, int L) {
    int i;
    for (i = L - 1; i >= 0; i--) {
        if (a[i] != b[i]) return a[i] > b[i] ? 1 : -1;
    }
    return 0;
}

static void cf_add(uint32_t *a, const uint32_t *b, int L) {
    uint64_t c = 0;
    int i;
    for (i = 0; i < L; i++) {
        c += (uint64_t)a[i] + b[i];
        a[i] = (uint32_t)c;
        c >>= 32;
    }
}

static void cf_sub(uint32_t *a, const uint32_t *b, int L) {
    int64_t br = 0;
    int i;
    for (i = 0; i < L; i++) {
        int64_t d = (int64_t)a[i] - (int64_t)b[i] - br;
        if (d < 0) { d += ((int64_t)1 << 32); br = 1; } else br = 0;
        a[i] = (uint32_t)d;
    }
}

static void cf_shr1(uint32_t *a, int L) {
    int i;
    for (i = 0; i < L; i++) {
        a[i] >>= 1;
        if (i + 1 < L) a[i] |= (a[i + 1] & 1u) << 31;
    }
}

static int cf_iszero(const uint32_t *a, int L) {
    int i;
    for (i = 0; i < L; i++) if (a[i]) return 0;
    return 1;
}

static int cf_bitlen(const uint32_t *a, int L) {
    int i;
    for (i = L - 1; i >= 0; i--) {
        if (a[i]) {
            int b = 0;
            uint32_t v = a[i];
            while (v) { b++; v >>= 1; }
            return i * 32 + b;
        }
    }
    return 0;
}

/* dst = src << s (bits), truncated to L limbs; dst != src */
static void cf_shl(uint32_t *dst, const uint32_t *src, int s, int L) {
    int ls = s / 32, bs = s % 32, i;
    for (i = 0; i < L; i++) dst[i] = 0;
    for (i = 0; i + ls < L; i++) {
        uint64_t v = (uint64_t)src[i] << bs;
        dst[i + ls] |= (uint32_t)v;
        if (i + ls + 1 < L) dst[i + ls + 1] |= (uint32_t)(v >> 32);
    }
}

/* dst = a*a truncated to L limbs; dst != a */
static void cf_sqr(uint32_t *dst, const uint32_t *a, int L) {
    int i, j;
    for (i = 0; i < L; i++) dst[i] = 0;
    for (i = 0; i < L; i++) {
        uint64_t carry = 0;
        if (!a[i]) continue;
        for (j = 0; i + j < L; j++) {
            uint64_t t = (uint64_t)a[i] * a[j] + dst[i + j] + carry;
            dst[i + j] = (uint32_t)t;
            carry = t >> 32;
        }
    }
}

/* res = floor(sqrt(num)); num is destroyed. */
static void cf_isqrt(uint32_t *num, uint32_t *res, uint32_t *bit, uint32_t *t, int L) {
    int b = cf_bitlen(num, L), i;
    for (i = 0; i < L; i++) { res[i] = 0; bit[i] = 0; }
    if (b == 0) return;
    {
        int p = (b - 1) & ~1;
        bit[p / 32] = (uint32_t)1 << (p % 32);
    }
    while (!cf_iszero(bit, L)) {
        memcpy(t, res, sizeof(uint32_t) * (size_t)L);
        cf_add(t, bit, L);
        if (cf_cmp(num, t, L) >= 0) {
            cf_sub(num, t, L);
            cf_shr1(res, L);
            cf_add(res, bit, L);
        } else {
            cf_shr1(res, L);
        }
        cf_shr1(bit, L);
        cf_shr1(bit, L);
    }
}

seq_t a(idx_t n) {
    unsigned long long nn = (unsigned long long)n;
    int F = (int)(32 * ((4 * (nn + 30) + 128) / 32 + 1));
    int d = 2, L, i, k;
    uint32_t *c, *tmp, *y, *num, *bit, *t, *A, *B, *s;
    seq_t result = 0;
    while (((unsigned long long)1 << (d + 1)) * 29ULL / 100ULL < (unsigned long long)(F + 30)) d++;
    L = (3 * F + 200) / 32 + 2;
    c = (uint32_t *)calloc((size_t)L, sizeof(uint32_t));
    tmp = (uint32_t *)calloc((size_t)L, sizeof(uint32_t));
    y = (uint32_t *)calloc((size_t)L, sizeof(uint32_t));
    num = (uint32_t *)calloc((size_t)L, sizeof(uint32_t));
    bit = (uint32_t *)calloc((size_t)L, sizeof(uint32_t));
    t = (uint32_t *)calloc((size_t)L, sizeof(uint32_t));
    A = (uint32_t *)calloc((size_t)L, sizeof(uint32_t));
    B = (uint32_t *)calloc((size_t)L, sizeof(uint32_t));
    s = (uint32_t *)calloc((size_t)L, sizeof(uint32_t));

    /* c = c(d) */
    for (k = 0; k < d; k++) {
        cf_sqr(tmp, c, L);
        memcpy(c, tmp, sizeof(uint32_t) * (size_t)L);
        {
            int j = 0;
            while (j < L) { if (++c[j] != 0) break; j++; }
        }
    }
    cf_shl(y, c, F, L);
    for (k = 0; k < d - 1; k++) {
        cf_shl(num, y, F, L);
        cf_isqrt(num, y, bit, t, L);
    }
    /* Euclid on y / 2^F */
    memcpy(A, y, sizeof(uint32_t) * (size_t)L);
    for (i = 0; i < L; i++) B[i] = 0;
    B[F / 32] = (uint32_t)1 << (F % 32);
    for (k = 0; ; k++) {
        seq_t q = 0;
        int sh;
        uint32_t *sw;
        if (cf_iszero(B, L)) { result = 0; break; }
        sh = cf_bitlen(A, L) - cf_bitlen(B, L);
        if (sh >= 0) {
            cf_shl(s, B, sh, L);
            for (i = sh; i >= 0; i--) {
                q = q + q;
                if (cf_cmp(A, s, L) >= 0) { cf_sub(A, s, L); q += 1; }
                cf_shr1(s, L);
            }
        }
        if ((unsigned long long)k == nn) { result = q; break; }
        sw = A; A = B; B = sw;
    }
    free(c); free(tmp); free(y); free(num); free(bit); free(t);
    free(A); free(B); free(s);
    return result;
}
