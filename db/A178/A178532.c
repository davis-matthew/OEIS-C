/*
 * A178532  Partial sums of problimes (third definition, A003068).
 * https://oeis.org/A178532
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = Sum_{i=1..n} A003068(i), where A003068(1) = 2, A003068(n)
 *            = A003068(n-1) + ceiling(1/Product_{i=1..n-1}(1-1/A003068(i)))
 * Range:     u8 n <= 11, u16 n <= 45, u32 n <= 45, u64 n <= 45, u128 n <= 45,
 *            big any n
 * Validated: partial, pass, 45 terms through n = 45 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <string.h>

static size_t A003068_bitlen_big(const uint32_t *x, size_t len) {
    if (len == 0) return 0;
    uint32_t t = x[len - 1];
    size_t b = 0;
    while (t) { b++; t >>= 1; }
    return (len - 1) * 32 + b;
}

static int A003068_cmp_big(const uint32_t *x, size_t xl, const uint32_t *y, size_t yl) {
    if (xl != yl) return xl < yl ? -1 : 1;
    while (xl > 0) {
        xl--;
        if (x[xl] != y[xl]) return x[xl] < y[xl] ? -1 : 1;
    }
    return 0;
}

static uint32_t A003068_limb_at(const uint32_t *x, size_t len, size_t i) {
    return i < len ? x[i] : 0;
}

static uint64_t A003068_top_bits(const uint32_t *x, size_t len, size_t s) {
    size_t idx = s / 32;
    unsigned off = (unsigned)(s % 32);
    uint64_t hi = ((uint64_t)A003068_limb_at(x, len, idx + 2) << 32) | A003068_limb_at(x, len, idx + 1);
    uint64_t lo = A003068_limb_at(x, len, idx);
    if (off == 0) return (hi << 32) | lo;
    return (hi << (32 - off)) | (lo >> off);
}

static uint32_t *A003068_bD = NULL, *A003068_bN = NULL, *A003068_bT = NULL;
static size_t A003068_lD = 0, A003068_lN = 0, A003068_bcap = 0;
static uint64_t *A003068_av = NULL;
static idx_t A003068_alen = 0, A003068_acap = 0;

static void A003068_ensure_cap(size_t need) {
    if (need <= A003068_bcap) return;
    size_t nc = A003068_bcap ? A003068_bcap : 64;
    while (nc < need) nc *= 2;
    A003068_bD = (uint32_t *)realloc(A003068_bD, nc * sizeof(uint32_t));
    A003068_bN = (uint32_t *)realloc(A003068_bN, nc * sizeof(uint32_t));
    A003068_bT = (uint32_t *)realloc(A003068_bT, nc * sizeof(uint32_t));
    A003068_bcap = nc;
}

static size_t A003068_mul_small(uint32_t *out, const uint32_t *x, size_t len, uint32_t m) {
    uint64_t carry = 0;
    size_t i;
    for (i = 0; i < len; i++) {
        uint64_t t = (uint64_t)x[i] * m + carry;
        out[i] = (uint32_t)t;
        carry = t >> 32;
    }
    while (carry) {
        out[len++] = (uint32_t)carry;
        carry >>= 32;
    }
    while (len > 0 && out[len - 1] == 0) len--;
    return len;
}

static void A003068_extend_to(idx_t n) {
    if (n + 1 > A003068_acap) {
        idx_t nc = A003068_acap ? A003068_acap : 1024;
        while (nc < n + 1) nc *= 2;
        A003068_av = (uint64_t *)realloc(A003068_av, nc * sizeof(uint64_t));
        A003068_acap = nc;
    }
    if (A003068_alen == 0) {
        A003068_ensure_cap(64);
        A003068_av[1] = 2;
        A003068_bD[0] = 2; A003068_lD = 1;
        A003068_bN[0] = 1; A003068_lN = 1;
        A003068_alen = 1;
    }
    while (A003068_alen < n) {
        size_t bl = A003068_bitlen_big(A003068_bD, A003068_lD);
        size_t s = bl > 62 ? bl - 62 : 0;
        uint64_t Dt = A003068_top_bits(A003068_bD, A003068_lD, s);
        uint64_t Nt = A003068_top_bits(A003068_bN, A003068_lN, s);
        uint64_t q = Dt / (Nt + 1);
        int exact = 0;
        A003068_ensure_cap(A003068_lD + 4);
        for (;;) {
            size_t tl = A003068_mul_small(A003068_bT, A003068_bN, A003068_lN, (uint32_t)(q + 1));
            int c = A003068_cmp_big(A003068_bT, tl, A003068_bD, A003068_lD);
            if (c > 0) break;
            q++;
            if (c == 0) { exact = 1; break; }
        }
        if (!exact) {
            size_t tl = A003068_mul_small(A003068_bT, A003068_bN, A003068_lN, (uint32_t)q);
            exact = (A003068_cmp_big(A003068_bT, tl, A003068_bD, A003068_lD) == 0);
        }
        uint64_t next = A003068_av[A003068_alen] + q + (exact ? 0 : 1);
        A003068_alen++;
        A003068_av[A003068_alen] = next;
        A003068_ensure_cap(A003068_lD + 4);
        A003068_lD = A003068_mul_small(A003068_bD, A003068_bD, A003068_lD, (uint32_t)next);
        A003068_lN = A003068_mul_small(A003068_bN, A003068_bN, A003068_lN, (uint32_t)(next - 1));
    }
}

static seq_t A003068_a(idx_t n) {
    if (n < 1) return 0;
    if (n > A003068_alen) A003068_extend_to(n);
    return (seq_t)A003068_av[n];
}

seq_t a(idx_t n) {
    seq_t s = 0;
    idx_t i;
    if (n < 1) return 0;
    A003068_a(n);
    for (i = 1; i <= n; i++) s += A003068_a(i);
    return s;
}
