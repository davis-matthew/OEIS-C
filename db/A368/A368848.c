/*
 * A368848  Triangle read by rows: T(n, k) = denominator(M(n, k)) where M is
 *          the inverse matrix of A368846.
 * https://oeis.org/A368848
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl, frac
 * Formula:   T(n,k) = denominator(M(n,k)), where M is the inverse of the
 *            lower-triangular matrix A(n,k) = A368846. Column k is found by
 *            forward substitution: M(k,k) = 1/A(k,k), M(m,k) =
 *            -Sum_{j=k..m-1} A(m,j)*M(j,k) / A(m,m) for m > k. Every rational
 *            is stored exactly as s * N * Prod_{p <= 2n+1} p^e(p), where...
 * Range:     u8 n <= 13, u16 n <= 43, u32 n <= 134, u64 n <= 526,
 *            u128 n <= 2078, big any n
 * Validated: full, pass, 11476 terms through n = 11475 (2026-11-26)
 * Helpers:   isqrt
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/isqrt.h"

typedef struct { uint32_t *d; size_t len, cap; } A368848_bn;

static void A368848_reserve(A368848_bn *a, size_t c) {
    if (c > a->cap) {
        size_t nc = c * 2 + 4;
        a->d = (uint32_t *)realloc(a->d, nc * sizeof(uint32_t));
        a->cap = nc;
    }
}
static void A368848_trim(A368848_bn *a) {
    while (a->len && a->d[a->len - 1] == 0) a->len--;
}
static void A368848_setu(A368848_bn *a, uint32_t v) {
    A368848_reserve(a, 1);
    a->len = 0;
    if (v) { a->d[0] = v; a->len = 1; }
}
static void A368848_copy(A368848_bn *dst, const A368848_bn *src) {
    A368848_reserve(dst, src->len ? src->len : 1);
    if (src->len) memcpy(dst->d, src->d, src->len * sizeof(uint32_t));
    dst->len = src->len;
}
static void A368848_mulu(A368848_bn *a, uint32_t m) {
    uint64_t c = 0;
    size_t i;
    if (m == 0) { a->len = 0; return; }
    for (i = 0; i < a->len; i++) {
        uint64_t t = (uint64_t)a->d[i] * m + c;
        a->d[i] = (uint32_t)t;
        c = t >> 32;
    }
    if (c) { A368848_reserve(a, a->len + 1); a->d[a->len++] = (uint32_t)c; }
}
static uint32_t A368848_modu(const A368848_bn *a, uint32_t m) {
    uint64_t r = 0;
    size_t i = a->len;
    while (i-- > 0) r = ((r << 32) | a->d[i]) % m;
    return (uint32_t)r;
}
static void A368848_divu(A368848_bn *a, uint32_t m) {
    uint64_t r = 0;
    size_t i = a->len;
    while (i-- > 0) {
        uint64_t cur = (r << 32) | a->d[i];
        a->d[i] = (uint32_t)(cur / m);
        r = cur % m;
    }
    A368848_trim(a);
}
static void A368848_add(A368848_bn *a, const A368848_bn *b) {
    size_t n = (a->len > b->len ? a->len : b->len) + 1, i;
    uint64_t c = 0;
    A368848_reserve(a, n);
    for (i = a->len; i < n; i++) a->d[i] = 0;
    for (i = 0; i < n; i++) {
        uint64_t t = (uint64_t)a->d[i] + (i < b->len ? b->d[i] : 0) + c;
        a->d[i] = (uint32_t)t;
        c = t >> 32;
    }
    a->len = n;
    A368848_trim(a);
}
static int A368848_cmp(const A368848_bn *a, const A368848_bn *b) {
    size_t i;
    if (a->len != b->len) return a->len < b->len ? -1 : 1;
    i = a->len;
    while (i-- > 0)
        if (a->d[i] != b->d[i]) return a->d[i] < b->d[i] ? -1 : 1;
    return 0;
}
/* a -= b, requires a >= b */
static void A368848_sub(A368848_bn *a, const A368848_bn *b) {
    int64_t br = 0;
    size_t i;
    for (i = 0; i < a->len; i++) {
        int64_t t = (int64_t)a->d[i] - (i < b->len ? (int64_t)b->d[i] : 0) - br;
        if (t < 0) { t += ((int64_t)1 << 32); br = 1; } else br = 0;
        a->d[i] = (uint32_t)t;
    }
    A368848_trim(a);
}
static void A368848_mulpow(A368848_bn *a, uint32_t p, long e) {
    while (e > 0) {
        uint32_t m = 1;
        while (e > 0 && (uint64_t)m * p <= 0xFFFFFFFFULL) { m *= p; e--; }
        A368848_mulu(a, m);
    }
}

static long A368848_vpbinom(uint64_t a, uint64_t b, uint64_t p) {
    long s = 0;
    uint64_t q;
    for (q = p; q <= a; q *= p) {
        s += (long)(a / q - b / q - (a - b) / q);
        if (q > a / p) break;
    }
    return s;
}

/* exponents of |A368846(m,j)|; returns 0 if the entry is zero */
static int A368848_texp(idx_t m, idx_t j, size_t P, const uint32_t *pr, long *out) {
    size_t i;
    if (j == 0) {
        for (i = 0; i < P; i++) out[i] = 0;
        return m == 0;
    }
    if (2 * j - 1 < m || j > m) return 0;
    for (i = 0; i < P; i++) {
        uint64_t p = pr[i];
        out[i] = (p == 2 ? 1 : 0)
               + A368848_vpbinom(2 * j - 1, m, p)
               + A368848_vpbinom(2 * m + 1, 2 * j, p);
    }
    return 1;
}

seq_t a(idx_t n) {
    idx_t r = (isqrt(8 * n + 1) - 1) / 2;
    while ((r + 1) * (r + 2) / 2 <= n) ++r;
    while (r > 0 && r * (r + 1) / 2 > n) --r;
    idx_t k = n - r * (r + 1) / 2;

    /* primes up to 2r+1 */
    size_t L = (size_t)(2 * r + 1), i, P = 0;
    if (L < 2) L = 2;
    bool *comp = (bool *)calloc(L + 1, sizeof(bool));
    uint32_t *pr = (uint32_t *)malloc((L + 1) * sizeof(uint32_t));
    for (i = 2; i <= L; i++) {
        if (!comp[i]) {
            size_t q;
            pr[P++] = (uint32_t)i;
            for (q = i * i; q <= L; q += i) comp[q] = true;
        }
    }
    free(comp);

    size_t cnt = (size_t)(r - k + 1);
    A368848_bn *N = (A368848_bn *)calloc(cnt, sizeof(A368848_bn));
    int *sg = (int *)calloc(cnt, sizeof(int));
    long *E = (long *)calloc(cnt * P + 1, sizeof(long));
    long *TE = (long *)calloc(cnt * P + 1, sizeof(long));   /* per-term exponents */
    int *tsg = (int *)calloc(cnt + 1, sizeof(int));
    size_t *tj = (size_t *)calloc(cnt + 1, sizeof(size_t));
    long *te = (long *)calloc(P + 1, sizeof(long));
    long *emin = (long *)calloc(P + 1, sizeof(long));
    A368848_bn pos = {NULL, 0, 0}, neg = {NULL, 0, 0}, tmp = {NULL, 0, 0};

    idx_t m;
    for (m = k; m <= r; m++) {
        size_t mm = (size_t)(m - k), t, nt = 0;
        long *Em = E + mm * P;
        A368848_texp(m, m, P, pr, te); /* diagonal, always nonzero */
        if (m == k) {
            A368848_setu(&N[mm], 1);
            sg[mm] = 1;
            for (i = 0; i < P; i++) Em[i] = -te[i];
            continue;
        }
        idx_t j;
        for (j = k; j < m; j++) {
            size_t jj = (size_t)(j - k);
            if (sg[jj] == 0) continue;
            long *TEt = TE + nt * P;
            if (!A368848_texp(m, j, P, pr, TEt)) continue;
            for (i = 0; i < P; i++) TEt[i] += E[jj * P + i];
            tsg[nt] = sg[jj] * ((((m + j) & 1) != 0) ? -1 : 1);
            tj[nt] = jj;
            nt++;
        }
        if (nt == 0) { sg[mm] = 0; A368848_setu(&N[mm], 0); continue; }
        for (i = 0; i < P; i++) {
            emin[i] = TE[i];
            for (t = 1; t < nt; t++)
                if (TE[t * P + i] < emin[i]) emin[i] = TE[t * P + i];
        }
        A368848_setu(&pos, 0);
        A368848_setu(&neg, 0);
        for (t = 0; t < nt; t++) {
            A368848_copy(&tmp, &N[tj[t]]);
            for (i = 0; i < P; i++)
                A368848_mulpow(&tmp, pr[i], TE[t * P + i] - emin[i]);
            if (tsg[t] > 0) A368848_add(&pos, &tmp);
            else A368848_add(&neg, &tmp);
        }
        int c = A368848_cmp(&pos, &neg), s;
        if (c == 0) { sg[mm] = 0; A368848_setu(&N[mm], 0); continue; }
        if (c > 0) { A368848_sub(&pos, &neg); A368848_copy(&N[mm], &pos); s = 1; }
        else { A368848_sub(&neg, &pos); A368848_copy(&N[mm], &neg); s = -1; }
        sg[mm] = -s;
        for (i = 0; i < P; i++) {
            Em[i] = emin[i] - te[i];
            while (A368848_modu(&N[mm], pr[i]) == 0) {
                A368848_divu(&N[mm], pr[i]);
                Em[i]++;
            }
        }
    }

    seq_t res = 1;
    if (sg[cnt - 1] != 0) {
        long *Er = E + (cnt - 1) * P;
        for (i = 0; i < P; i++) {
            long e;
            for (e = Er[i]; e < 0; e++) res *= (seq_t)pr[i];
        }
    }

    for (i = 0; i < cnt; i++) free(N[i].d);
    free(N); free(sg); free(E); free(TE); free(tsg); free(tj); free(te); free(emin);
    free(pos.d); free(neg.d); free(tmp.d); free(pr);
    return res;
}
