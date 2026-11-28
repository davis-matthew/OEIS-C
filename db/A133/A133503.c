/*
 * A133503  Numbers for which iteration of the powertrain map of A133500 takes
 *          a record number of steps to converge.
 * https://oeis.org/A133503
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   search, not a closed form. steps(m) = 0 if m is a fixed point of
 *            the powertrain map P = A133500, else 1 + steps(P(m)); a(1) = 0
 *            and a(k+1) = the least m with steps(m) > steps(a(k)). For each
 *            digit length L, P(m) depends only on the multiset of digit
 *            pairs, so P(m) = 2^a 3^b 5^c 7^d (or 0). The co...
 * Range:     u8 n <= 5, u16 n <= 7, u32 n <= 10, u64 n <= 11, u128 n <= 11,
 *            big any n
 * Validated: partial, pass, 11 terms through n = 11 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

typedef struct { long e[4]; int zero; } A_tup;

static const int A_DV[10][4] = {
    {0,0,0,0},{0,0,0,0},{1,0,0,0},{0,1,0,0},{2,0,0,0},
    {0,0,1,0},{1,1,0,0},{0,0,0,1},{3,0,0,0},{0,2,0,0}
};

#define A_MAXP 6
#define A_MAXL 12

/* ---------- big decimal of 2^a 3^b 5^c 7^d ---------- */
static unsigned char *A_dig = NULL; static size_t A_dcap = 0;
static uint32_t *A_limb = NULL; static size_t A_lcap = 0;

static void A_mul(size_t *len, uint64_t m)
{
    uint64_t carry = 0;
    size_t i;
    for (i = 0; i < *len; i++) {
        uint64_t t = (uint64_t)A_limb[i] * m + carry;
        A_limb[i] = (uint32_t)(t % 1000000000u);
        carry = t / 1000000000u;
    }
    while (carry) {
        A_limb[(*len)++] = (uint32_t)(carry % 1000000000u);
        carry /= 1000000000u;
    }
}

static size_t A_make_digits(const long *ex)
{
    long z = ex[0] < ex[2] ? ex[0] : ex[2];
    long rem[4];
    static const uint64_t prm[4] = {2, 3, 5, 7};
    static const long chunk[4] = {29, 19, 13, 11};
    size_t est, lc, len, D, td, i, pos;
    int j;
    uint32_t top;
    rem[0] = ex[0] - z; rem[1] = ex[1]; rem[2] = ex[2] - z; rem[3] = ex[3];
    est = (size_t)((rem[0] * 302 + rem[1] * 478 + rem[2] * 699 + rem[3] * 846) / 1000) + 2;
    lc = est / 9 + 3;
    if (lc > A_lcap) {
        A_limb = (uint32_t *)realloc(A_limb, lc * sizeof(uint32_t));
        A_lcap = lc;
    }
    len = 1; A_limb[0] = 1;
    for (j = 0; j < 4; j++) {
        while (rem[j] > 0) {
            long k = rem[j] < chunk[j] ? rem[j] : chunk[j];
            uint64_t m = 1;
            long q;
            for (q = 0; q < k; q++) m *= prm[j];
            A_mul(&len, m);
            rem[j] -= k;
        }
    }
    top = A_limb[len - 1];
    td = 0;
    { uint32_t t = top; do { td++; t /= 10; } while (t); }
    D = td + 9 * (len - 1) + (size_t)z;
    if (D + 1 > A_dcap) {
        A_dcap = D + 64;
        A_dig = (unsigned char *)realloc(A_dig, A_dcap);
    }
    pos = 0;
    { uint32_t t = top; size_t q;
      for (q = 0; q < td; q++) { A_dig[td - 1 - q] = (unsigned char)(t % 10); t /= 10; } }
    pos = td;
    for (i = len - 1; i-- > 0; ) {
        uint32_t t = A_limb[i];
        int q;
        for (q = 8; q >= 0; q--) { A_dig[pos + q] = (unsigned char)(t % 10); t /= 10; }
        pos += 9;
    }
    for (i = 0; i < (size_t)z; i++) A_dig[pos++] = 0;
    return D;
}

/* powertrain of a digit string, as a prime-exponent tuple */
static void A_P_digits(const unsigned char *dg, size_t D, A_tup *out)
{
    size_t i;
    int j;
    out->zero = 0;
    for (j = 0; j < 4; j++) out->e[j] = 0;
    for (i = 0; i + 1 < D; i += 2) {
        int b = dg[i], e = dg[i + 1];
        if (e == 0) continue;
        if (b == 0) { out->zero = 1; return; }
        for (j = 0; j < 4; j++) out->e[j] += (long)A_DV[b][j] * e;
    }
    if (D % 2 == 1) {
        int t = dg[D - 1];
        if (t == 0) { out->zero = 1; return; }
        for (j = 0; j < 4; j++) out->e[j] += A_DV[t][j];
    }
}

static int A_same(const A_tup *x, const A_tup *y)
{
    int j;
    if (x->zero || y->zero) return x->zero == y->zero;
    for (j = 0; j < 4; j++) if (x->e[j] != y->e[j]) return 0;
    return 1;
}

/* ---------- memo for trajectory values ---------- */
#define A_HBITS 20
static uint64_t *A_hkey = NULL;
static short *A_hval = NULL;
static unsigned char *A_hocc = NULL;
static size_t A_hcnt = 0;

static int A_steps_general(const A_tup *U, int depth)
{
    uint64_t key = 0;
    int keyok = 1, j, s;
    size_t h = 0, D;
    A_tup V;
    if (U->zero) return 0;
    if (depth > 500) return 0;
    for (j = 0; j < 4; j++) {
        if (U->e[j] < 0 || U->e[j] >= 65535) keyok = 0;
        else key |= (uint64_t)U->e[j] << (16 * j);
    }
    if (keyok) {
        h = (size_t)((key * 0x9E3779B97F4A7C15ULL) >> (64 - A_HBITS));
        while (A_hocc[h]) {
            if (A_hkey[h] == key) return A_hval[h];
            h = (h + 1) & (((size_t)1 << A_HBITS) - 1);
        }
    }
    D = A_make_digits(U->e);
    A_P_digits(A_dig, D, &V);
    if (A_same(&V, U)) s = 0;
    else s = 1 + A_steps_general(&V, depth + 1);
    if (keyok && A_hcnt < ((size_t)3 << (A_HBITS - 2))) {
        h = (size_t)((key * 0x9E3779B97F4A7C15ULL) >> (64 - A_HBITS));
        while (A_hocc[h]) h = (h + 1) & (((size_t)1 << A_HBITS) - 1);
        A_hocc[h] = 1; A_hkey[h] = key; A_hval[h] = (short)s; A_hcnt++;
    }
    return s;
}

/* ---------- reachable products of up to 6 pair factors ---------- */
static uint32_t *A_ent = NULL;   /* (packed << 3) | minpairs, sorted */
static size_t A_nent = 0;
static short *A_st = NULL;       /* steps of each entry, -1 unknown */

static uint32_t A_pack(long a, long b, long c, long d)
{
    return (uint32_t)a | ((uint32_t)b << 8) | ((uint32_t)c << 15) | ((uint32_t)d << 21);
}
static void A_unpack(uint32_t p, long *e)
{
    e[0] = (long)(p & 255u); e[1] = (long)((p >> 8) & 127u);
    e[2] = (long)((p >> 15) & 63u); e[3] = (long)((p >> 21) & 63u);
}
static int A_inb(const long *e)
{
    return e[0] >= 0 && e[1] >= 0 && e[2] >= 0 && e[3] >= 0 &&
           e[0] < 256 && e[1] < 128 && e[2] < 64 && e[3] < 64;
}
static int A_cmpu32(const void *x, const void *y)
{
    uint32_t a = *(const uint32_t *)x, b = *(const uint32_t *)y;
    return a < b ? -1 : (a > b ? 1 : 0);
}
static long A_index(uint32_t p)
{
    size_t lo = 0, hi = A_nent;
    while (lo < hi) {
        size_t mid = (lo + hi) / 2;
        uint32_t v = A_ent[mid] >> 3;
        if (v == p) return (long)mid;
        if (v < p) lo = mid + 1; else hi = mid;
    }
    return -1;
}
static int A_mp(const long *e)
{
    long i;
    if (!A_inb(e)) return 99;
    i = A_index(A_pack(e[0], e[1], e[2], e[3]));
    return i < 0 ? 99 : (int)(A_ent[i] & 7u);
}

static int A_steps_entry(long idx)
{
    if (A_st[idx] < 0) {
        A_tup T, V;
        size_t D;
        A_unpack(A_ent[idx] >> 3, T.e);
        T.zero = 0;
        D = A_make_digits(T.e);
        A_P_digits(A_dig, D, &V);
        A_st[idx] = (short)(A_same(&V, &T) ? 0 : 1 + A_steps_general(&V, 1));
    }
    return A_st[idx];
}

static void A_build(void)
{
    uint32_t fac[100];
    int nf = 0, v, j, m;
    uint64_t *seen;
    uint32_t *list;
    size_t cap = 1 << 16, n = 0, s0, s1, i;
    for (v = 0; v < 100; v++) {
        int b = v / 10, e = v % 10, q, dup = 0;
        long ex[4];
        uint32_t p;
        if (e == 0 || b <= 1) continue;
        for (j = 0; j < 4; j++) ex[j] = (long)A_DV[b][j] * e;
        p = A_pack(ex[0], ex[1], ex[2], ex[3]);
        for (q = 0; q < nf; q++) if (fac[q] == p) dup = 1;
        if (!dup) fac[nf++] = p;
    }
    seen = (uint64_t *)calloc((size_t)1 << 21, sizeof(uint64_t));
    list = (uint32_t *)malloc(cap * sizeof(uint32_t));
    list[n++] = 0u;  /* tuple 1, minpairs 0 */
    seen[0] |= 1u;
    s0 = 0; s1 = 1;
    for (m = 1; m <= A_MAXP; m++) {
        for (i = s0; i < s1; i++) {
            long e[4], f[4], g[4];
            int q;
            A_unpack(list[i] >> 3, e);
            for (q = 0; q < nf; q++) {
                uint32_t p;
                A_unpack(fac[q], f);
                for (j = 0; j < 4; j++) g[j] = e[j] + f[j];
                if (!A_inb(g)) continue;
                p = A_pack(g[0], g[1], g[2], g[3]);
                if (seen[p >> 6] & ((uint64_t)1 << (p & 63))) continue;
                seen[p >> 6] |= (uint64_t)1 << (p & 63);
                if (n == cap) { cap *= 2; list = (uint32_t *)realloc(list, cap * sizeof(uint32_t)); }
                list[n++] = (p << 3) | (uint32_t)m;
            }
        }
        s0 = s1; s1 = n;
    }
    free(seen);
    qsort(list, n, sizeof(uint32_t), A_cmpu32);
    A_ent = list; A_nent = n;
    A_st = (short *)malloc(n * sizeof(short));
    for (i = 0; i < n; i++) A_st[i] = -1;
    A_hkey = (uint64_t *)malloc(((size_t)1 << A_HBITS) * sizeof(uint64_t));
    A_hval = (short *)malloc(((size_t)1 << A_HBITS) * sizeof(short));
    A_hocc = (unsigned char *)calloc((size_t)1 << A_HBITS, 1);
}

/* ---------- smallest number with steps > r ---------- */
static uint32_t *A_G = NULL; static size_t A_nG = 0, A_Gcap = 0;

static void A_gpush(uint32_t p)
{
    if (A_nG == A_Gcap) {
        A_Gcap = A_Gcap ? 2 * A_Gcap : 1024;
        A_G = (uint32_t *)realloc(A_G, A_Gcap * sizeof(uint32_t));
    }
    A_G[A_nG++] = p;
}

static int A_feasible(int rem, int odd, const long *P)
{
    size_t i;
    int j, t;
    for (i = 0; i < A_nG; i++) {
        long T[4], c[4];
        int ok = 1;
        A_unpack(A_G[i], T);
        for (j = 0; j < 4; j++) { c[j] = T[j] - P[j]; if (c[j] < 0) ok = 0; }
        if (!ok) continue;
        if (!odd) {
            if (A_mp(c) <= rem) return 1;
        } else {
            for (t = 1; t <= 9; t++) {
                long c2[4];
                int ok2 = 1;
                for (j = 0; j < 4; j++) { c2[j] = c[j] - A_DV[t][j]; if (c2[j] < 0) ok2 = 0; }
                if (ok2 && A_mp(c2) <= rem) return 1;
            }
        }
    }
    return 0;
}

static int A_find_min(int r, uint64_t *out_m, int *out_s)
{
    int L;
    for (L = 2; L <= A_MAXL; L++) {
        int k = L / 2, odd = L & 1, p, j;
        size_t i, w;
        long P[4] = {0, 0, 0, 0};
        uint64_t m = 0;
        A_nG = 0;
        for (i = 0; i < A_nent; i++) {
            int mp = (int)(A_ent[i] & 7u);
            if (mp > k) continue;
            if (!odd) {
                if (A_steps_entry((long)i) >= r) A_gpush(A_ent[i] >> 3);
            } else {
                long e[4];
                int t;
                A_unpack(A_ent[i] >> 3, e);
                for (t = 1; t <= 9; t++) {
                    long q[4];
                    long idx;
                    for (j = 0; j < 4; j++) q[j] = e[j] + A_DV[t][j];
                    if (!A_inb(q)) continue;
                    idx = A_index(A_pack(q[0], q[1], q[2], q[3]));
                    if (idx < 0) continue;
                    if (A_steps_entry(idx) >= r) A_gpush(A_ent[idx] >> 3);
                }
            }
        }
        if (A_nG == 0) continue;
        qsort(A_G, A_nG, sizeof(uint32_t), A_cmpu32);
        w = 1;
        for (i = 1; i < A_nG; i++) if (A_G[i] != A_G[w - 1]) A_G[w++] = A_G[i];
        A_nG = w;
        for (p = 0; p < k; p++) {
            int v, found = 0;
            for (v = (p == 0 ? 10 : 0); v < 100; v++) {
                int b = v / 10, e = v % 10;
                long np[4];
                if (e != 0 && b == 0) continue;
                for (j = 0; j < 4; j++) np[j] = P[j] + (e ? (long)A_DV[b][j] * e : 0);
                if (A_feasible(k - p - 1, odd, np)) {
                    for (j = 0; j < 4; j++) P[j] = np[j];
                    m = m * 100 + (uint64_t)v;
                    found = 1;
                    break;
                }
            }
            if (!found) return 0;
        }
        if (odd) {
            int t, found = 0;
            for (t = 1; t <= 9; t++) {
                long np[4];
                for (j = 0; j < 4; j++) np[j] = P[j] + A_DV[t][j];
                if (A_feasible(0, 0, np)) {
                    for (j = 0; j < 4; j++) P[j] = np[j];
                    m = m * 10 + (uint64_t)t;
                    found = 1;
                    break;
                }
            }
            if (!found) return 0;
        }
        {
            long idx = A_index(A_pack(P[0], P[1], P[2], P[3]));
            if (idx < 0) return 0;
            *out_s = 1 + A_steps_entry(idx);
        }
        *out_m = m;
        return 1;
    }
    return 0;
}

static uint64_t A_rec[64];
static int A_nrec = 0;
static int A_r = 0;
static int A_failed = 0;

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    if (A_nrec == 0) {
        A_build();
        A_rec[1] = 0;
        A_nrec = 1;
        A_r = 0;
    }
    while ((idx_t)A_nrec < n) {
        uint64_t m;
        int s;
        if (A_failed || A_nrec >= 63) return 0;
        if (!A_find_min(A_r, &m, &s)) { A_failed = 1; return 0; }
        A_rec[++A_nrec] = m;
        A_r = s;
    }
    return (seq_t)A_rec[n];
}
