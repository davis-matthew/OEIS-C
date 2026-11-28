/*
 * A178899  Numbers which are both primes and problimes (third definition).
 * https://oeis.org/A178899
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   A000040 INTERSECTION A003068: primes p that are also problimes
 *            (problimes: b(1)=2,
 *            b(n)=b(n-1)+ceiling(1/Product_{i<n}(1-1/b(i)))); computed by
 *            generating problimes exactly with multi-limb integers and
 *            keeping those that are prime
 * Range:     u8 n <= 21, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <string.h>

static size_t pb_bitlen(const uint32_t *x, size_t len) {
    if (len == 0) return 0;
    uint32_t t = x[len - 1];
    size_t b = 0;
    while (t) { b++; t >>= 1; }
    return (len - 1) * 32 + b;
}

static int pb_cmp(const uint32_t *x, size_t xl, const uint32_t *y, size_t yl) {
    if (xl != yl) return xl < yl ? -1 : 1;
    while (xl > 0) {
        xl--;
        if (x[xl] != y[xl]) return x[xl] < y[xl] ? -1 : 1;
    }
    return 0;
}

static uint32_t pb_limb(const uint32_t *x, size_t len, size_t i) {
    return i < len ? x[i] : 0;
}

static uint64_t pb_top(const uint32_t *x, size_t len, size_t s) {
    size_t idx = s / 32;
    unsigned off = (unsigned)(s % 32);
    uint64_t hi = ((uint64_t)pb_limb(x, len, idx + 2) << 32) | pb_limb(x, len, idx + 1);
    uint64_t lo = pb_limb(x, len, idx);
    if (off == 0) return (hi << 32) | lo;
    return (hi << (32 - off)) | (lo >> off);
}

static uint32_t *pbD = NULL, *pbN = NULL, *pbT = NULL;
static size_t pbl_D = 0, pbl_N = 0, pbcap = 0;
static uint64_t *pav = NULL;
static uint64_t palen = 0, pacap = 0;

static void pb_ensure_cap(size_t need) {
    if (need <= pbcap) return;
    size_t nc = pbcap ? pbcap : 64;
    while (nc < need) nc *= 2;
    pbD = (uint32_t *)realloc(pbD, nc * sizeof(uint32_t));
    pbN = (uint32_t *)realloc(pbN, nc * sizeof(uint32_t));
    pbT = (uint32_t *)realloc(pbT, nc * sizeof(uint32_t));
    pbcap = nc;
}

static size_t pb_mul_small(uint32_t *out, const uint32_t *x, size_t len, uint32_t m) {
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

static void pb_extend_to(uint64_t n) {
    if (n + 1 > pacap) {
        uint64_t nc = pacap ? pacap : 1024;
        while (nc < n + 1) nc *= 2;
        pav = (uint64_t *)realloc(pav, nc * sizeof(uint64_t));
        pacap = nc;
    }
    if (palen == 0) {
        pb_ensure_cap(64);
        pav[1] = 2;
        pbD[0] = 2; pbl_D = 1;
        pbN[0] = 1; pbl_N = 1;
        palen = 1;
    }
    while (palen < n) {
        size_t bl = pb_bitlen(pbD, pbl_D);
        size_t s = bl > 62 ? bl - 62 : 0;
        uint64_t Dt = pb_top(pbD, pbl_D, s);
        uint64_t Nt = pb_top(pbN, pbl_N, s);
        uint64_t q = Dt / (Nt + 1);
        int exact = 0;
        pb_ensure_cap(pbl_D + 4);
        for (;;) {
            size_t tl = pb_mul_small(pbT, pbN, pbl_N, (uint32_t)(q + 1));
            int c = pb_cmp(pbT, tl, pbD, pbl_D);
            if (c > 0) break;
            q++;
            if (c == 0) { exact = 1; break; }
        }
        if (!exact) {
            size_t tl = pb_mul_small(pbT, pbN, pbl_N, (uint32_t)q);
            exact = (pb_cmp(pbT, tl, pbD, pbl_D) == 0);
        }
        uint64_t next = pav[palen] + q + (exact ? 0 : 1);
        palen++;
        pav[palen] = next;
        pb_ensure_cap(pbl_D + 4);
        pbl_D = pb_mul_small(pbD, pbD, pbl_D, (uint32_t)next);
        pbl_N = pb_mul_small(pbN, pbN, pbl_N, (uint32_t)(next - 1));
    }
}

static int pb_is_prime(uint64_t v) {
    uint64_t i;
    if (v < 2) return 0;
    if (v % 2 == 0) return v == 2;
    for (i = 3; i * i <= v; i += 2)
        if (v % i == 0) return 0;
    return 1;
}

static uint64_t *pres = NULL;
static uint64_t pres_len = 0, pres_cap = 0;
static uint64_t pscan = 0;

seq_t a(idx_t n) {
    if (n < 1) return (seq_t)0;
    while (pres_len < (uint64_t)n) {
        uint64_t v;
        pscan++;
        pb_extend_to(pscan);
        v = pav[pscan];
        if (pb_is_prime(v)) {
            if (pres_len + 1 > pres_cap) {
                pres_cap = pres_cap ? pres_cap * 2 : 256;
                pres = (uint64_t *)realloc(pres, pres_cap * sizeof(uint64_t));
            }
            pres[pres_len++] = v;
        }
    }
    return (seq_t)pres[n - 1];
}
