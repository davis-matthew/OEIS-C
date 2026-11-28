/*
 * A246142  Limiting block extension of A004539 (base-2 representation of
 *          sqrt(2)) with first term as initial block.
 * https://oeis.org/A246142
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base, more
 * Formula:   search, not a closed form. m(0) = 1, and m(j) is the least i >
 *            m(j-1) with s(i..i+j-1) = s(m(j-1)..m(j-1)+j-1), where s =
 *            A004539 (binary digits of sqrt(2)). Then a(n) = s(m(n-1) + n -
 *            1). The bits of sqrt(2) come from a Newton iteration for
 *            1/sqrt(2), using NTT multiplication modulo 2^64 - 2^32...
 * Range:     u8 n <= 24, u16 n <= 24, u32 n <= 24, u64 n <= 24, u128 n <= 24,
 *            big any n
 * Validated: partial, pass, 24 terms through n = 24 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

/* ---------------- Goldilocks-prime NTT ---------------- */
#define GP 0xFFFFFFFF00000001ULL

static inline uint64_t g_mul(uint64_t a, uint64_t b) {
    unsigned __int128 x = (unsigned __int128)a * b;
    uint64_t lo = (uint64_t)x;
    uint64_t hi = (uint64_t)(x >> 64);
    uint64_t hh = hi >> 32, hl = hi & 0xFFFFFFFFULL;
    uint64_t t0 = lo - hh;
    if (hh > lo) t0 -= 0xFFFFFFFFULL;
    uint64_t t1 = hl * 0xFFFFFFFFULL;
    uint64_t r = t0 + t1;
    if (r < t1) r += 0xFFFFFFFFULL;
    if (r >= GP) r -= GP;
    return r;
}
static inline uint64_t g_add(uint64_t a, uint64_t b) {
    uint64_t s = a + b;
    if (s < a) s += 0xFFFFFFFFULL;
    if (s >= GP) s -= GP;
    return s;
}
static inline uint64_t g_sub(uint64_t a, uint64_t b) {
    uint64_t d = a - b;
    if (a < b) d -= 0xFFFFFFFFULL;
    return d;
}
static uint64_t g_pow(uint64_t b, uint64_t e) {
    uint64_t r = 1;
    while (e) { if (e & 1) r = g_mul(r, b); b = g_mul(b, b); e >>= 1; }
    return r;
}
static void g_ntt(uint64_t *a, size_t n, int inv) {
    size_t i, j, k, len;
    for (i = 1, j = 0; i < n; i++) {
        size_t bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) { uint64_t t = a[i]; a[i] = a[j]; a[j] = t; }
    }
    uint64_t *wt = (uint64_t *)malloc((n / 2 + 1) * sizeof(uint64_t));
    for (len = 2; len <= n; len <<= 1) {
        uint64_t w = g_pow(7, (GP - 1) / len);
        if (inv) w = g_pow(w, GP - 2);
        size_t half = len >> 1;
        wt[0] = 1;
        for (k = 1; k < half; k++) wt[k] = g_mul(wt[k - 1], w);
        for (i = 0; i < n; i += len) {
            uint64_t *x = a + i, *y = a + i + half;
            for (k = 0; k < half; k++) {
                uint64_t u = x[k];
                uint64_t v = g_mul(y[k], wt[k]);
                x[k] = g_add(u, v);
                y[k] = g_sub(u, v);
            }
        }
    }
    free(wt);
    if (inv) {
        uint64_t ni = g_pow((uint64_t)n, GP - 2);
        for (i = 0; i < n; i++) a[i] = g_mul(a[i], ni);
    }
}

/* ---------------- minimal bignum (uint32 limbs, little endian) ---------------- */
typedef struct { uint32_t *d; size_t n; } bn_t;

static void bn_norm(bn_t *x) { while (x->n && x->d[x->n - 1] == 0) x->n--; }
static bn_t bn_alloc(size_t n) {
    bn_t r; r.n = n; r.d = (uint32_t *)calloc(n ? n : 1, sizeof(uint32_t)); return r;
}
static void bn_free(bn_t *x) { free(x->d); x->d = NULL; x->n = 0; }
static bn_t bn_from_u64(uint64_t v) {
    bn_t r = bn_alloc(2);
    r.d[0] = (uint32_t)v; r.d[1] = (uint32_t)(v >> 32);
    bn_norm(&r); return r;
}
static int bn_cmp(const bn_t *a, const bn_t *b) {
    if (a->n != b->n) return a->n > b->n ? 1 : -1;
    size_t i;
    for (i = a->n; i-- > 0;)
        if (a->d[i] != b->d[i]) return a->d[i] > b->d[i] ? 1 : -1;
    return 0;
}
static bn_t bn_add(const bn_t *a, const bn_t *b) {
    size_t n = (a->n > b->n ? a->n : b->n) + 1, i;
    bn_t r = bn_alloc(n);
    uint64_t c = 0;
    for (i = 0; i < n; i++) {
        c += (uint64_t)(i < a->n ? a->d[i] : 0) + (i < b->n ? b->d[i] : 0);
        r.d[i] = (uint32_t)c; c >>= 32;
    }
    bn_norm(&r); return r;
}
static bn_t bn_sub(const bn_t *a, const bn_t *b) { /* a >= b */
    bn_t r = bn_alloc(a->n);
    int64_t br = 0;
    size_t i;
    for (i = 0; i < a->n; i++) {
        int64_t v = (int64_t)a->d[i] - (int64_t)(i < b->n ? b->d[i] : 0) - br;
        if (v < 0) { v += 4294967296LL; br = 1; } else br = 0;
        r.d[i] = (uint32_t)v;
    }
    bn_norm(&r); return r;
}
static bn_t bn_shl(const bn_t *a, size_t s) {
    if (a->n == 0) return bn_alloc(0);
    size_t ws = s >> 5, bs = s & 31, i;
    bn_t r = bn_alloc(a->n + ws + 1);
    for (i = 0; i < a->n; i++) {
        uint64_t v = (uint64_t)a->d[i] << bs;
        r.d[i + ws] |= (uint32_t)v;
        r.d[i + ws + 1] |= (uint32_t)(v >> 32);
    }
    bn_norm(&r); return r;
}
static bn_t bn_shr(const bn_t *a, size_t s) {
    size_t ws = s >> 5, bs = s & 31, i;
    if (ws >= a->n) return bn_alloc(0);
    size_t rn = a->n - ws;
    bn_t r = bn_alloc(rn);
    for (i = 0; i < rn; i++) {
        uint64_t v = a->d[i + ws];
        if (i + ws + 1 < a->n) v |= (uint64_t)a->d[i + ws + 1] << 32;
        r.d[i] = (uint32_t)(v >> bs);
    }
    bn_norm(&r); return r;
}
static bn_t bn_pow2(size_t e) {
    bn_t r = bn_alloc(e / 32 + 1);
    r.d[e / 32] = 1u << (e % 32);
    return r;
}
static void bn_unpack(const bn_t *a, uint64_t *f, size_t cnt, unsigned B) {
    uint64_t mask = (1ULL << B) - 1;
    size_t i;
    for (i = 0; i < cnt; i++) {
        size_t bp = i * B, w = bp >> 5, off = bp & 31;
        uint64_t v = 0;
        if (w < a->n) v = (uint64_t)a->d[w] >> off;
        if (w + 1 < a->n) v |= (uint64_t)a->d[w + 1] << (32 - off);
        f[i] = v & mask;
    }
}
static bn_t bn_mul(const bn_t *a, const bn_t *b) {
    if (a->n == 0 || b->n == 0) return bn_alloc(0);
    size_t mn = a->n < b->n ? a->n : b->n;
    size_t i, j;
    if (mn < 48) {
        bn_t r = bn_alloc(a->n + b->n);
        for (i = 0; i < a->n; i++) {
            uint64_t c = 0;
            for (j = 0; j < b->n; j++) {
                uint64_t t = (uint64_t)a->d[i] * b->d[j] + r.d[i + j] + c;
                r.d[i + j] = (uint32_t)t; c = t >> 32;
            }
            r.d[i + b->n] = (uint32_t)c;
        }
        bn_norm(&r); return r;
    }
    unsigned B = 20;
    size_t la = (a->n * 32 + B - 1) / B, lb = (b->n * 32 + B - 1) / B;
    if ((la < lb ? la : lb) > ((size_t)1 << 23)) {
        B = 16;
        la = (a->n * 32 + B - 1) / B; lb = (b->n * 32 + B - 1) / B;
    }
    size_t n = 1;
    while (n < la + lb) n <<= 1;
    int same = (a == b) || (a->d == b->d && a->n == b->n);
    uint64_t *fa = (uint64_t *)calloc(n, sizeof(uint64_t));
    bn_unpack(a, fa, la, B);
    g_ntt(fa, n, 0);
    uint64_t *fb = fa;
    if (!same) {
        fb = (uint64_t *)calloc(n, sizeof(uint64_t));
        bn_unpack(b, fb, lb, B);
        g_ntt(fb, n, 0);
    }
    for (i = 0; i < n; i++) fa[i] = g_mul(fa[i], fb[i]);
    if (!same) free(fb);
    g_ntt(fa, n, 1);
    bn_t r = bn_alloc(a->n + b->n + 1);
    uint64_t carry = 0, mask = (1ULL << B) - 1;
    for (i = 0; i < n || carry; i++) {
        uint64_t x = (i < n ? fa[i] : 0) + carry;
        uint64_t dg = x & mask;
        carry = x >> B;
        if (!dg) continue;
        size_t bp = i * B, w = bp >> 5, off = bp & 31;
        uint64_t v = dg << off;
        if (w < r.n) r.d[w] |= (uint32_t)v;
        if (w + 1 < r.n) r.d[w + 1] |= (uint32_t)(v >> 32);
    }
    free(fa);
    bn_norm(&r); return r;
}

/* ---------------- sqrt(2) bits via Newton for 1/sqrt(2) ---------------- */
static bn_t gY;          /* gY / 2^gp ~ 1/sqrt(2), error <= ~2 units */
static size_t gp = 0;
static bn_t gS;          /* gS = floor(sqrt(2) * 2^gN), exact */
static size_t gN = 0, nbits = 0;

static void newton_step(void) {
    size_t p = gp, q = 2 * p - 8;
    bn_t sq = bn_mul(&gY, &gY);
    bn_t t = bn_shl(&sq, 1); bn_free(&sq);
    bn_t pw = bn_pow2(2 * p);
    int neg = bn_cmp(&t, &pw) > 0;
    bn_t e = neg ? bn_sub(&t, &pw) : bn_sub(&pw, &t);
    bn_free(&t); bn_free(&pw);
    bn_t ye = bn_mul(&gY, &e); bn_free(&e);
    bn_t c = bn_shr(&ye, 3 * p + 1 - q); bn_free(&ye);
    bn_t ys = bn_shl(&gY, q - p);
    bn_t yn = neg ? bn_sub(&ys, &c) : bn_add(&ys, &c);
    bn_free(&ys); bn_free(&c); bn_free(&gY);
    gY = yn; gp = q;
}

static void extract_bits(void) {
    size_t N = gp - 64;
    bn_t S = bn_shr(&gY, 63);
    uint64_t F = 0;
    if (gY.n > 0) F |= gY.d[0];
    if (gY.n > 1) F |= (uint64_t)gY.d[1] << 32;
    F &= (1ULL << 63) - 1;
    if (F < 64 || F > (1ULL << 63) - 64) {
        /* exact correction: S = isqrt(2^(2N+1)) */
        bn_t two = bn_from_u64(2), one = bn_from_u64(1);
        if (bn_cmp(&S, &two) >= 0) { bn_t t = bn_sub(&S, &two); bn_free(&S); S = t; }
        else { bn_free(&S); S = bn_alloc(0); }
        bn_t target = bn_pow2(2 * N + 1);
        bn_t sq;
        for (;;) {
            sq = bn_mul(&S, &S);
            if (bn_cmp(&sq, &target) <= 0) break;
            bn_free(&sq);
            bn_t t = bn_sub(&S, &one); bn_free(&S); S = t;
        }
        bn_t D = bn_sub(&target, &sq);
        bn_free(&sq); bn_free(&target);
        for (;;) {
            bn_t s2 = bn_shl(&S, 1);
            bn_t s21 = bn_add(&s2, &one); bn_free(&s2);
            if (bn_cmp(&D, &s21) < 0) { bn_free(&s21); break; }
            bn_t nd = bn_sub(&D, &s21); bn_free(&D); D = nd; bn_free(&s21);
            bn_t ns = bn_add(&S, &one); bn_free(&S); S = ns;
        }
        bn_free(&D); bn_free(&two); bn_free(&one);
    }
    bn_free(&gS);
    gS = S; gN = N; nbits = N + 1;
}

static void ensure_bits(size_t need) {
    if (need <= nbits) return;
    if (gp == 0) { gY = bn_from_u64(3037000499ULL); gp = 32; }
    while (gp < need + 64) newton_step();
    extract_bits();
}

/* k-th binary digit of sqrt(2), k >= 1 (A004539) */
static inline int sbit(size_t k) {
    size_t pos = gN + 1 - k;
    return (int)((gS.d[pos >> 5] >> (pos & 31)) & 1u);
}

/* ---------------- index sequence ---------------- */
static size_t *ms_arr = NULL;
static size_t ms_cnt = 0, ms_cap = 0;

static void extend_ms(size_t upto) {
    if (ms_cap < upto + 1) {
        size_t nc = ms_cap ? ms_cap : 64;
        while (nc < upto + 1) nc *= 2;
        ms_arr = (size_t *)realloc(ms_arr, nc * sizeof(size_t));
        ms_cap = nc;
    }
    if (ms_cnt == 0) { ms_arr[0] = 1; ms_cnt = 1; }
    while (ms_cnt <= upto) {
        size_t j = ms_cnt;
        size_t m = ms_arr[j - 1];
        size_t i = m + 1;
        for (;;) {
            if (i + j - 1 > nbits) ensure_bits(i + j - 1);
            size_t k = 0;
            while (k < j && sbit(i + k) == sbit(m + k)) k++;
            if (k == j) break;
            i++;
        }
        ms_arr[j] = i;
        ms_cnt++;
    }
}

seq_t a(idx_t n) {
    if (n < 1) return (seq_t)0;
    size_t nn = (size_t)n;
    extend_ms(nn - 1);
    size_t pos = ms_arr[nn - 1] + nn - 1;
    ensure_bits(pos);
    return (seq_t)sbit(pos);
}
