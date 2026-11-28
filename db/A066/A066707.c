/*
 * A066707  Incrementally largest terms in the continued fraction for the
 *          constant given by Sum_{k>=0} A033308(k) / 2^k =
 *          2.89104866587305422....
 * https://oeis.org/A066707
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base, more
 * Formula:   a(n) = n-th record (strictly larger than all before) among the
 *            continued-fraction terms of x = Sum_{k>=0} A033308(k)/2^(k+1) =
 *            2.891048...; search: x is approximated by N/2^K (K digits of
 *            A033308), its continued fraction is computed exactly by Lehmer's
 *            Euclidean algorithm while the remainders sta...
 * Range:     u8 n <= 5, u16 n <= 6, u32 n <= 7, u64 n <= 7, u128 n <= 7,
 *            big any n
 * Validated: partial, pass, 7 terms through n = 7 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

typedef struct { uint64_t *v; long n; } oA066707_BN;

static void oA066707_norm(oA066707_BN *a) { while (a->n > 0 && a->v[a->n - 1] == 0) a->n--; }

static long oA066707_bl(const oA066707_BN *a) {
    if (a->n == 0) return 0;
    uint64_t t = a->v[a->n - 1];
    long b = 0;
    while (t) { b++; t >>= 1; }
    return 64 * (a->n - 1) + b;
}

static int oA066707_cmp(const oA066707_BN *a, const oA066707_BN *b) {
    if (a->n != b->n) return a->n < b->n ? -1 : 1;
    for (long i = a->n - 1; i >= 0; i--)
        if (a->v[i] != b->v[i]) return a->v[i] < b->v[i] ? -1 : 1;
    return 0;
}

static void oA066707_sub(oA066707_BN *a, const oA066707_BN *b) {
    uint64_t borrow = 0;
    for (long i = 0; i < a->n; i++) {
        if (i >= b->n && !borrow) break;
        uint64_t ai = a->v[i], bi = (i < b->n) ? b->v[i] : 0;
        uint64_t t1 = ai - bi, br1 = (ai < bi);
        uint64_t t2 = t1 - borrow, br2 = (t1 < borrow);
        a->v[i] = t2;
        borrow = br1 | br2;
    }
    oA066707_norm(a);
}

static void oA066707_shr1(oA066707_BN *a) {
    for (long i = 0; i < a->n; i++) {
        uint64_t hi = (i + 1 < a->n) ? (a->v[i + 1] << 63) : 0;
        a->v[i] = (a->v[i] >> 1) | hi;
    }
    oA066707_norm(a);
}

static void oA066707_shl(oA066707_BN *dst, const oA066707_BN *src, long s) {
    long ls = s / 64; int bs = (int)(s % 64);
    for (long i = 0; i < ls; i++) dst->v[i] = 0;
    for (long i = 0; i <= src->n; i++) {
        uint64_t cur = (i < src->n) ? src->v[i] : 0;
        uint64_t prev = (i > 0) ? src->v[i - 1] : 0;
        dst->v[ls + i] = bs ? ((cur << bs) | (prev >> (64 - bs))) : cur;
    }
    dst->n = src->n + ls + 1;
    oA066707_norm(dst);
}

static uint64_t oA066707_extract(const oA066707_BN *a, long s) {
    long limb = s / 64; int off = (int)(s % 64);
    uint64_t lo = (limb < a->n) ? (a->v[limb] >> off) : 0;
    if (off && limb + 1 < a->n) lo |= a->v[limb + 1] << (64 - off);
    return lo;
}

/* out = c1*A + c2*B, known to be nonnegative; A >= B */
static void oA066707_lin(oA066707_BN *out, const oA066707_BN *A, const oA066707_BN *B,
                         __int128 c1, __int128 c2) {
    __int128 carry = 0;
    long n = A->n;
    const __int128 base = (__int128)1 << 64;
    for (long i = 0; i < n; i++) {
        __int128 acc = carry + c1 * (__int128)A->v[i];
        if (i < B->n) acc += c2 * (__int128)B->v[i];
        uint64_t low = (uint64_t)acc;
        out->v[i] = low;
        carry = (acc - (__int128)low) / base;
    }
    out->n = n;
    oA066707_norm(out);
}

#define OA066707_CAP 64
static uint64_t oA066707_recs[OA066707_CAP];
static int oA066707_nrec = 0;
static long long oA066707_K = 0;
static uint64_t oA066707_mx = 0;

static void oA066707_onq(uint64_t q) {
    if (q > oA066707_mx) {
        oA066707_mx = q;
        if (oA066707_nrec < OA066707_CAP) oA066707_recs[oA066707_nrec++] = q;
    }
}

static uint8_t *oA066707_digits(long long K) {
    uint8_t *dg = (uint8_t *)malloc((size_t)K + 16);
    uint32_t limit = 1u << 15;
    for (;;) {
        char *comp = (char *)calloc((size_t)limit + 1, 1);
        long long cnt = 0;
        for (uint32_t p = 2; p <= limit && cnt < K; p++) {
            if (comp[p]) continue;
            if ((uint64_t)p * p <= limit)
                for (uint32_t m = p * p; m <= limit; m += p) comp[m] = 1;
            char tmp[12]; int l = 0; uint32_t x = p;
            while (x) { tmp[l++] = (char)(x % 10); x /= 10; }
            while (l > 0 && cnt < K) dg[cnt++] = (uint8_t)tmp[--l];
        }
        free(comp);
        if (cnt >= K) break;
        limit *= 2;
    }
    return dg;
}

static oA066707_BN oA066707_mk(long L) {
    oA066707_BN b;
    b.v = (uint64_t *)calloc((size_t)L, sizeof(uint64_t));
    b.n = 0;
    return b;
}

static void oA066707_compute(long long K) {
    long L = (long)(K / 64) + 6;
    uint8_t *dg = oA066707_digits(K);
    oA066707_BN bufA = oA066707_mk(L), bufB = oA066707_mk(L);
    oA066707_BN bufT1 = oA066707_mk(L), bufT2 = oA066707_mk(L), bufS = oA066707_mk(L);
    oA066707_BN *A = &bufA, *B = &bufB, *T1 = &bufT1, *T2 = &bufT2, *S = &bufS;

    /* A = sum d_k 2^(K-1-k), so x ~ A / 2^K */
    for (long long k = 0; k < K; k++) {
        long long p = K - 1 - k;
        long limb = (long)(p / 64); int off = (int)(p % 64);
        unsigned __int128 t = (unsigned __int128)dg[k] << off;
        unsigned __int128 c = (unsigned __int128)A->v[limb] + (uint64_t)t;
        A->v[limb] = (uint64_t)c;
        c = (c >> 64) + (t >> 64);
        long i = limb + 1;
        while (c) {
            c += A->v[i];
            A->v[i] = (uint64_t)c;
            c >>= 64;
            i++;
        }
    }
    A->n = L; oA066707_norm(A);
    B->v[K / 64] = (uint64_t)1 << (K % 64);
    B->n = (long)(K / 64) + 1;

    oA066707_nrec = 0;
    oA066707_mx = 0;
    long T = (long)(K / 2) + 128;

    while (oA066707_bl(B) > T) {
        long la = oA066707_bl(A);
        long s = la - 62;
        __int128 x = (__int128)oA066707_extract(A, s);
        __int128 y = (__int128)oA066707_extract(B, s);
        __int128 cA = 1, cB = 0, cC = 0, cD = 1, tt;
        int steps = 0;
        for (;;) {
            if (y + cC <= 0 || y + cD <= 0) break;
            if (x + cA < 0 || x + cB < 0) break;
            __int128 q = (x + cA) / (y + cC);
            __int128 q2 = (x + cB) / (y + cD);
            if (q != q2 || q <= 0) break;
            tt = cA - q * cC; cA = cC; cC = tt;
            tt = cB - q * cD; cB = cD; cD = tt;
            tt = x - q * y; x = y; y = tt;
            oA066707_onq((uint64_t)q);
            steps++;
        }
        if (steps == 0) {
            long d = oA066707_bl(A) - oA066707_bl(B);
            if (d >= 63) break;
            uint64_t q = 0;
            oA066707_shl(S, B, d);
            for (long i = d; i >= 0; i--) {
                if (oA066707_cmp(A, S) >= 0) {
                    oA066707_sub(A, S);
                    q |= (uint64_t)1 << i;
                }
                oA066707_shr1(S);
            }
            oA066707_onq(q);
            oA066707_BN *tp = A; A = B; B = tp;
        } else {
            oA066707_lin(T1, A, B, cA, cB);
            oA066707_lin(T2, A, B, cC, cD);
            oA066707_BN *tp;
            tp = A; A = T1; T1 = tp;
            tp = B; B = T2; T2 = tp;
        }
    }
    free(bufA.v); free(bufB.v); free(bufT1.v); free(bufT2.v); free(bufS.v);
    free(dg);
    oA066707_K = K;
}

seq_t a(idx_t n) {
    if (n < 1) return 0;
    while ((idx_t)oA066707_nrec < n && oA066707_nrec < OA066707_CAP) {
        long long K = oA066707_K == 0 ? (1LL << 15) : oA066707_K * 2;
        if (K > (1LL << 27)) break;
        oA066707_compute(K);
    }
    if (n > (idx_t)oA066707_nrec) return 0;
    return (seq_t)oA066707_recs[n - 1];
}
