/*
 * A157805  Numerator of Euler(n,3).
 * https://oeis.org/A157805
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, frac
 * Formula:   a(n) = 2^(n+1) - 2 + [n==0] for even n; for odd n, a(n) =
 *            (2^(n+1)-2)*A006519(n+1) + (-1)^((n-1)/2)*A002425((n+1)/2)
 *            (Shevelev)
 * Range:     i8 n <= 6, i16 n <= 12, i32 n <= 20, i64 n <= 29, i128 n <= 29,
 *            big any n
 * Validated: partial, pass, 30 terms through n = 29 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static seq_t A006519_a(idx_t n) {
    seq_t x = (seq_t)n;
    return x & (-x);
}

static size_t tz_limbs(idx_t j) {
    uint64_t m = 2 * (uint64_t)j, lg = 1;
    while (((uint64_t)1 << lg) < m) lg++;
    return (size_t)((m * lg + 64) / 32 + 1);
}

static int tz_width(void) {
    seq_t x = 1;
    int w = 0;
    while (x != 0 && w < 300) { x = (seq_t)(x * 2); w++; }
    return w;
}

static uint32_t *tz_data = 0;
static size_t *tz_off = 0;
static size_t *tz_len = 0;
static idx_t tz_cap = 0;

static void tz_build(idx_t N) {
    idx_t j, k;
    size_t i, total = 0;
    free(tz_data); free(tz_off); free(tz_len);
    tz_off = (size_t *)malloc((size_t)(N + 1) * sizeof(size_t));
    tz_len = (size_t *)malloc((size_t)(N + 1) * sizeof(size_t));
    tz_off[0] = 0; tz_len[0] = 0;
    for (j = 1; j <= N; j++) {
        tz_off[j] = total;
        tz_len[j] = tz_limbs(j);
        total += tz_len[j];
    }
    tz_data = (uint32_t *)calloc(total, sizeof(uint32_t));
    tz_data[tz_off[1]] = 1;
    for (k = 2; k <= N; k++) {
        uint32_t *p = tz_data + tz_off[k];
        const uint32_t *q = tz_data + tz_off[k - 1];
        uint64_t carry = 0;
        for (i = 0; i < tz_len[k]; i++) {
            uint64_t x = carry;
            if (i < tz_len[k - 1]) x += (uint64_t)(k - 1) * q[i];
            p[i] = (uint32_t)x;
            carry = x >> 32;
        }
    }
    for (k = 2; k <= N; k++) {
        for (j = k; j <= N; j++) {
            uint32_t *p = tz_data + tz_off[j];
            const uint32_t *q = tz_data + tz_off[j - 1];
            uint64_t c1 = (uint64_t)(j - k), c2 = (uint64_t)(j - k + 2);
            size_t lq = tz_len[j - 1];
            uint64_t carry = 0;
            for (i = 0; i < tz_len[j]; i++) {
                uint64_t x = c2 * p[i] + carry;
                if (i < lq) x += c1 * q[i];
                p[i] = (uint32_t)x;
                carry = x >> 32;
            }
        }
    }
    tz_cap = N;
}

static seq_t A002425_a(idx_t n) {
    int W = tz_width();
    idx_t v, t, N;
    const uint32_t *p;
    size_t len;
    seq_t r = 0;

    if (n == 0) return 0;
    if (W < 300 && n > 300) return 0;

    if (n > tz_cap) {
        N = n;
        if (N < 2 * tz_cap) N = 2 * tz_cap;
        if (N < 32) N = 32;
        tz_build(N);
    }

    v = 0; t = n;
    while ((t & 1) == 0) { v++; t >>= 1; }
    v = 2 * n - 2 - v;

    p = tz_data + tz_off[n];
    len = tz_len[n];

    if (W < 300) {
        idx_t b = v + (idx_t)W;
        while (b > v) {
            idx_t bit;
            b--;
            bit = ((size_t)(b / 32) < len) ? ((p[b / 32] >> (b % 32)) & 1u) : 0;
            r = (seq_t)((r << 1) | (seq_t)bit);
        }
        return r;
    } else {
        size_t top = len;
        while (top > 0 && p[top - 1] == 0) top--;
        while (top > 0) {
            top--;
            r = (r << 32) | (seq_t)p[top];
        }
        return r >> v;
    }
}

seq_t a(idx_t n) {
    seq_t p = 1, base;
    idx_t i;
    for (i = 0; i < n + 1; i++) p = p * 2;
    base = p - 2;
    if ((n & 1) == 0) {
        if (n == 0) return base + 1;
        return base;
    }
    {
        seq_t r = base * A006519_a(n + 1);
        seq_t c = A002425_a((n + 1) / 2);
        if ((n & 3) == 1) return r + c;
        return r - c;
    }
}
