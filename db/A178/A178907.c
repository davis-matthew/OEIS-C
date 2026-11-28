/*
 * A178907  n-th prime + n-th problime (third definition).
 * https://oeis.org/A178907
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A000040(n) + A003068(n), where A000040 is the n-th prime
 *            (sieve) and A003068(1) = 2, A003068(n) = A003068(n-1) +
 *            ceiling(1/Product_{i=1..n-1}(1 - 1/A003068(i)))
 * Range:     u8 n <= 29, u16 n <= 63, u32 n <= 63, u64 n <= 63, u128 n <= 63,
 *            big any n
 * Validated: partial, pass, 63 terms through n = 63 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <string.h>

/* ---- A000040 ---- */
static uint64_t *A000040_primes = NULL;
static size_t A000040_count = 0;
static uint64_t A000040_limit = 0;

static void A000040_ensure(idx_t n)
{
    while ((idx_t)A000040_count < n) {
        uint64_t lim = A000040_limit < 64 ? 64 : A000040_limit * 2;
        unsigned char *comp = (unsigned char *)calloc((size_t)lim + 1, 1);
        uint64_t i, j;
        size_t cnt = 0;
        uint64_t *pr;
        if (!comp)
            return;
        for (i = 2; i * i <= lim; i++)
            if (!comp[i])
                for (j = i * i; j <= lim; j += i)
                    comp[j] = 1;
        for (i = 2; i <= lim; i++)
            if (!comp[i])
                cnt++;
        pr = (uint64_t *)malloc(cnt * sizeof(uint64_t));
        if (!pr) {
            free(comp);
            return;
        }
        cnt = 0;
        for (i = 2; i <= lim; i++)
            if (!comp[i])
                pr[cnt++] = i;
        free(comp);
        free(A000040_primes);
        A000040_primes = pr;
        A000040_count = cnt;
        A000040_limit = lim;
    }
}

static uint64_t A000040_a(idx_t n)
{
    if (n < 1)
        return 0;
    A000040_ensure(n);
    if ((idx_t)A000040_count < n)
        return 0;
    return A000040_primes[n - 1];
}

/* ---- A003068 ---- */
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

static uint64_t A003068_a(idx_t n) {
    if (n < 1) return 0;
    if (n > A003068_alen) A003068_extend_to(n);
    return A003068_av[n];
}

seq_t a(idx_t n) {
    if (n < 1) return (seq_t)0;
    return (seq_t)A000040_a(n) + (seq_t)A003068_a(n);
}
