/*
 * A185719  Final prime of the first member of A019518 that is divisible by
 *          43^n.
 * https://oeis.org/A185719
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base, more
 * Formula:   search: a(n) = least prime p such that the concatenation
 *            2357...p of all primes up to p (A019518) is divisible by 43^n.
 *            Method: a segmented mod-30 wheel sieve with small primes
 *            pre-sieved, plus a running residue of the concatenation mod 43^n
 * Range:     u8 n <= 1, u16 n <= 2, u32 n <= 4, u64 n <= 5, u128 n <= 5,
 *            big any n
 * Validated: partial, pass, 5 terms through n = 5 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#define A185719_SB ((uint64_t)1 << 17)
#define A185719_PAT ((uint64_t)323323)   /* 7*11*13*17*19 */

static const uint32_t A185719_W[8] = {1, 7, 11, 13, 17, 19, 23, 29};

typedef struct {
    bool small;
    uint64_t M, inv, r, T, T2;
    unsigned __int128 Mb, rb, Tb;
    uint64_t nextpow;
} A185719_state;

static unsigned __int128 A185719_mulmod128(unsigned __int128 x, unsigned __int128 y,
                                           unsigned __int128 m)
{
    unsigned __int128 r = 0;
    x %= m;
    while (y) {
        if (y & 1) { r += x; if (r >= m) r -= m; }
        x += x; if (x >= m) x -= m;
        y >>= 1;
    }
    return r;
}

static inline uint64_t A185719_red(uint64_t x, uint64_t M, uint64_t inv)
{
    uint64_t q = (uint64_t)(((unsigned __int128)x * inv) >> 64);
    x -= q * M;
    if (x >= M) x -= M;
    if (x >= M) x -= M;
    if (x >= M) x -= M;
    return x;
}

static void A185719_advance(A185719_state *s)
{
    s->nextpow *= 10;
    if (s->small) {
        s->T = A185719_red(s->T * 10, s->M, s->inv);
        s->T2 = A185719_red(s->T * s->T, s->M, s->inv);
    } else {
        s->Tb = A185719_mulmod128(s->Tb, 10, s->Mb);
    }
}

static bool A185719_stepone(A185719_state *s, uint64_t p)
{
    while (p >= s->nextpow) A185719_advance(s);
    if (s->small) {
        s->r = A185719_red(s->r * s->T + A185719_red(p, s->M, s->inv), s->M, s->inv);
        return s->r == 0;
    } else {
        unsigned __int128 x = A185719_mulmod128(s->rb, s->Tb, s->Mb);
        x = (x + ((unsigned __int128)p % s->Mb)) % s->Mb;
        s->rb = x;
        return x == 0;
    }
}

static uint64_t A185719_run(A185719_state *s, uint64_t lo, const uint32_t *buf, size_t cnt)
{
    size_t i = 0;
    if (!s->small) {
        for (; i < cnt; ++i) {
            uint64_t p = lo + buf[i];
            if (A185719_stepone(s, p)) return p;
        }
        return 0;
    }
    uint64_t M = s->M, inv = s->inv, r = s->r, T = s->T, T2 = s->T2;
    uint64_t np = s->nextpow;
    while (i < cnt) {
        uint64_t p1 = lo + buf[i];
        if (p1 >= np) {
            while (p1 >= s->nextpow) A185719_advance(s);
            T = s->T; T2 = s->T2; np = s->nextpow;
        }
        if (i + 1 < cnt && lo + buf[i + 1] < np) {
            uint64_t p2 = lo + buf[i + 1];
            uint64_t p1m = A185719_red(p1, M, inv);
            uint64_t r1 = A185719_red(r * T + p1m, M, inv);
            uint64_t r2 = A185719_red(r * T2 + p1m * T + p2, M, inv);
            if (r1 == 0) { s->r = 0; return p1; }
            if (r2 == 0) { s->r = 0; return p2; }
            r = r2;
            i += 2;
        } else {
            r = A185719_red(r * T + A185719_red(p1, M, inv), M, inv);
            if (r == 0) { s->r = 0; return p1; }
            i++;
        }
    }
    s->r = r;
    return 0;
}

static uint8_t *A185719_pattern = NULL;

static void A185719_build_pattern(void)
{
    if (A185719_pattern) return;
    uint64_t len = A185719_PAT + A185719_SB;
    uint8_t *pt = (uint8_t *)calloc((size_t)len, 1);
    static const uint32_t q[5] = {7, 11, 13, 17, 19};
    for (int t = 0; t < 5; ++t)
        for (int j = 0; j < 8; ++j) {
            uint64_t i0 = 0;
            while ((30 * i0 + A185719_W[j]) % q[t]) i0++;
            for (uint64_t i = i0; i < len; i += q[t]) pt[i] |= (uint8_t)(1u << j);
        }
    A185719_pattern = pt;
}

/* primes in [23, lim] */
static void A185719_gen(uint64_t lim, uint32_t **out, size_t *cnt)
{
    char *c = (char *)calloc((size_t)lim + 1, 1);
    size_t k = 0;
    for (uint64_t i = 2; i * i <= lim; ++i)
        if (!c[i]) for (uint64_t j = i * i; j <= lim; j += i) c[j] = 1;
    for (uint64_t i = 23; i <= lim; ++i) if (!c[i]) k++;
    uint32_t *arr = (uint32_t *)malloc((k + 1) * sizeof(uint32_t));
    k = 0;
    for (uint64_t i = 23; i <= lim; ++i) if (!c[i]) arr[k++] = (uint32_t)i;
    free(c);
    *out = arr;
    *cnt = k;
}

seq_t a(idx_t n)
{
    A185719_state s;
    unsigned __int128 Mb = 1;
    for (idx_t i = 0; i < n; ++i) Mb *= 43;
    s.Mb = Mb; s.rb = 0; s.Tb = 1;
    s.small = Mb < ((unsigned __int128)1 << 31);
    s.M = s.small ? (uint64_t)Mb : 1;
    s.inv = s.small ? (~(uint64_t)0) / s.M : 0;
    s.r = 0; s.T = 1; s.T2 = 1;
    s.nextpow = 1;

    static const uint32_t smallp[10] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29};
    for (int k = 0; k < 10; ++k)
        if (A185719_stepone(&s, smallp[k])) return (seq_t)smallp[k];

    A185719_build_pattern();

    int widx[30];
    for (int i = 0; i < 30; ++i) widx[i] = -1;
    for (int j = 0; j < 8; ++j) widx[A185719_W[j]] = j;

    const uint64_t SB = A185719_SB;
    uint64_t L = 1u << 12;
    uint32_t *bp = NULL;
    size_t nb = 0;
    A185719_gen(L, &bp, &nb);

    size_t cap = nb + 1, nact = 0;
    uint32_t *ap = (uint32_t *)malloc(cap * sizeof(uint32_t));
    uint32_t *ao = (uint32_t *)malloc(cap * 8 * sizeof(uint32_t));
    uint8_t *ab = (uint8_t *)malloc(cap * 8);

    uint8_t *seg = (uint8_t *)malloc((size_t)SB);
    uint32_t *buf = (uint32_t *)malloc((size_t)SB * 8 * sizeof(uint32_t));
    uint64_t lo = 0, result = 0;

    for (;;) {
        uint64_t hi = lo + 30 * SB;
        while (L * L < hi) {
            free(bp);
            L *= 2;
            A185719_gen(L, &bp, &nb);
            if (nb + 1 > cap) {
                cap = nb + 1;
                ap = (uint32_t *)realloc(ap, cap * sizeof(uint32_t));
                ao = (uint32_t *)realloc(ao, cap * 8 * sizeof(uint32_t));
                ab = (uint8_t *)realloc(ab, cap * 8);
            }
        }
        while (nact < nb && (uint64_t)bp[nact] * bp[nact] < hi) {
            uint64_t p = bp[nact];
            uint64_t mmin = (lo + p - 1) / p;
            if (mmin < p) mmin = p;
            for (int j = 0; j < 8; ++j) {
                uint64_t m = mmin + (uint64_t)(((int)A185719_W[j] - (int)(mmin % 30) + 30) % 30);
                uint64_t v = p * m;
                ao[nact * 8 + j] = (uint32_t)((v - lo) / 30);
                ab[nact * 8 + j] = (uint8_t)(1u << widx[v % 30]);
            }
            ap[nact] = (uint32_t)p;
            nact++;
        }

        memcpy(seg, A185719_pattern + (size_t)((lo / 30) % A185719_PAT), (size_t)SB);
        if (lo == 0) seg[0] = 0xFF; /* 1..29 handled separately */

        for (size_t k = 0; k < nact; ++k) {
            uint32_t p = ap[k];
            uint32_t *o = ao + k * 8;
            const uint8_t *b = ab + k * 8;
            uint32_t o0 = o[0], o1 = o[1], o2 = o[2], o3 = o[3];
            uint32_t o4 = o[4], o5 = o[5], o6 = o[6], o7 = o[7];
            uint32_t mx = o0;
            if (o1 > mx) mx = o1; if (o2 > mx) mx = o2; if (o3 > mx) mx = o3;
            if (o4 > mx) mx = o4; if (o5 > mx) mx = o5; if (o6 > mx) mx = o6;
            if (o7 > mx) mx = o7;
            uint8_t b0 = b[0], b1 = b[1], b2 = b[2], b3 = b[3];
            uint8_t b4 = b[4], b5 = b[5], b6 = b[6], b7 = b[7];
            while (mx < (uint32_t)SB) {
                seg[o0] |= b0; seg[o1] |= b1; seg[o2] |= b2; seg[o3] |= b3;
                seg[o4] |= b4; seg[o5] |= b5; seg[o6] |= b6; seg[o7] |= b7;
                o0 += p; o1 += p; o2 += p; o3 += p;
                o4 += p; o5 += p; o6 += p; o7 += p;
                mx += p;
            }
            o[0] = o0; o[1] = o1; o[2] = o2; o[3] = o3;
            o[4] = o4; o[5] = o5; o[6] = o6; o[7] = o7;
            for (int j = 0; j < 8; ++j) {
                uint32_t i = o[j];
                uint8_t bb = b[j];
                for (; i < (uint32_t)SB; i += p) seg[i] |= bb;
                o[j] = i - (uint32_t)SB;
            }
        }

        size_t cnt = 0;
        for (uint32_t i = 0; i < (uint32_t)SB; ++i) {
            unsigned c = (unsigned)(~seg[i]) & 0xFFu;
            while (c) {
                int j = __builtin_ctz(c);
                c &= c - 1;
                buf[cnt++] = 30 * i + A185719_W[j];
            }
        }
        uint64_t f = A185719_run(&s, lo, buf, cnt);
        if (f) { result = f; break; }
        lo = hi;
    }

    free(seg); free(buf); free(ap); free(ao); free(ab); free(bp);
    return (seq_t)result;
}
