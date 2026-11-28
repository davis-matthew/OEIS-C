/*
 * A204086  Least term of A004767 with exactly 2n divisors.
 * https://oeis.org/A204086
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = min over d|2n of A(d)*B(2n/d), where A(d) is the least
 *            product of primes == 1 (mod 4) with d divisors, and B(m) is the
 *            least product of primes == 3 (mod 4) with m divisors having an
 *            odd number of odd exponents (so that B == 3 mod 4); computed by
 *            memoized search over ordered factorizations...
 * Range:     u8 n <= 4, u16 n <= 10, u32 n <= 22, u64 n <= 40, u128 n <= 82,
 *            big any n
 * Validated: full, pass, 2098 terms through n = 2098 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/mem.h"

#define A204086_NP 70

static uint64_t A204086_PR[2][A204086_NP];
static bool A204086_prinit = false;
static idx_t *A204086_D;
static size_t A204086_ND;
static seq_t *A204086_MV;
static unsigned char *A204086_MS;   /* 0 unknown, 1 finite, 2 infinite */
static seq_t *A204086_PW;
static unsigned char *A204086_PS;

static void A204086_init_primes(void) {
    int c0 = 0, c1 = 0;
    uint64_t p;
    if (A204086_prinit) return;
    for (p = 3; c0 < A204086_NP || c1 < A204086_NP; p += 2) {
        uint64_t q;
        bool pr = true;
        for (q = 3; q * q <= p; q += 2)
            if (p % q == 0) { pr = false; break; }
        if (!pr) continue;
        if ((p & 3) == 1) { if (c0 < A204086_NP) A204086_PR[0][c0++] = p; }
        else { if (c1 < A204086_NP) A204086_PR[1][c1++] = p; }
    }
    A204086_prinit = true;
}

static int A204086_cmul(seq_t x, seq_t y, seq_t *out) {
    seq_t w = x * y;
    if (x != 0 && w / x != y) return 0;
    *out = w;
    return 1;
}

static size_t A204086_find(idx_t m) {
    size_t lo = 0, hi = A204086_ND - 1;
    while (lo < hi) {
        size_t mid = (lo + hi) / 2;
        if (A204086_D[mid] < m) lo = mid + 1; else hi = mid;
    }
    return lo;
}

/* p_{c,i}^(D[di]-1), returns 1 if finite */
static int A204086_pow(int c, int i, size_t di, seq_t *out) {
    size_t k = ((size_t)c * A204086_NP + (size_t)i) * A204086_ND + di;
    if (A204086_PS[k] == 0) {
        uint64_t e = (uint64_t)A204086_D[di] - 1;
        seq_t res = (seq_t)1, b = (seq_t)A204086_PR[c][i];
        int rok = 1, bok = 1;
        while (e) {
            if (e & 1) {
                if (!bok) { rok = 0; break; }
                if (!A204086_cmul(res, b, &res)) { rok = 0; break; }
            }
            e >>= 1;
            if (e && bok) {
                if (!A204086_cmul(b, b, &b)) bok = 0;
            }
        }
        if (rok) { A204086_PW[k] = res; A204086_PS[k] = 1; }
        else A204086_PS[k] = 2;
    }
    if (A204086_PS[k] == 1) { *out = A204086_PW[k]; return 1; }
    return 0;
}

static int A204086_rec(int c, int i, size_t mi, int par, seq_t *out) {
    size_t k;
    idx_t m = A204086_D[mi];
    seq_t best = 0;
    bool have = false;
    size_t dj;
    if (m == 1) {
        if (par == 0) { *out = (seq_t)1; return 1; }
        return 0;
    }
    if (i >= A204086_NP) return 0;
    k = (((size_t)c * A204086_NP + (size_t)i) * A204086_ND + mi) * 2 + (size_t)par;
    if (A204086_MS[k] == 1) { *out = A204086_MV[k]; return 1; }
    if (A204086_MS[k] == 2) return 0;
    for (dj = 1; dj < A204086_ND; dj++) {
        idx_t d = A204086_D[dj];
        seq_t pw, s, v;
        int np = par;
        if (d > m) break;
        if (m % d != 0) continue;
        if (!A204086_pow(c, i, dj, &pw)) continue;
        if (c == 1 && ((d - 1) & 1)) np ^= 1;
        if (!A204086_rec(c, i + 1, A204086_find(m / d), np, &s)) continue;
        if (!A204086_cmul(pw, s, &v)) continue;
        if (!have || v < best) { best = v; have = true; }
    }
    if (have) { A204086_MV[k] = best; A204086_MS[k] = 1; *out = best; return 1; }
    A204086_MS[k] = 2;
    return 0;
}

seq_t a(idx_t n) {
    idx_t N = n * 2, t = N, p;
    size_t cap = 1, i, j, nmemo, npw;
    seq_t best = 0;
    bool have = false;

    A204086_init_primes();

    /* divisors of N */
    A204086_D = (idx_t *)malloc(sizeof(idx_t) * 4096);
    cap = 4096;
    A204086_ND = 1;
    A204086_D[0] = 1;
    for (p = 2; p * p <= t; p++) {
        if (t % p) continue;
        {
            int e = 0;
            size_t old = A204086_ND, r;
            idx_t pk = 1;
            while (t % p == 0) { t /= p; e++; }
            for (r = 0; r < (size_t)e; r++) {
                pk *= p;
                for (j = 0; j < old; j++) {
                    if (A204086_ND >= cap) {
                        cap *= 2;
                        A204086_D = (idx_t *)realloc(A204086_D, sizeof(idx_t) * cap);
                    }
                    A204086_D[A204086_ND++] = A204086_D[j] * pk;
                }
            }
        }
    }
    if (t > 1) {
        size_t old = A204086_ND;
        for (j = 0; j < old; j++) {
            if (A204086_ND >= cap) {
                cap *= 2;
                A204086_D = (idx_t *)realloc(A204086_D, sizeof(idx_t) * cap);
            }
            A204086_D[A204086_ND++] = A204086_D[j] * t;
        }
    }
    /* sort */
    for (i = 1; i < A204086_ND; i++) {
        idx_t x = A204086_D[i];
        j = i;
        while (j > 0 && A204086_D[j - 1] > x) { A204086_D[j] = A204086_D[j - 1]; j--; }
        A204086_D[j] = x;
    }

    nmemo = 2 * (size_t)A204086_NP * A204086_ND * 2;
    npw = 2 * (size_t)A204086_NP * A204086_ND;
    A204086_MV = mem_new(seq_t, nmemo);
    A204086_MS = (unsigned char *)calloc(nmemo, 1);
    A204086_PW = mem_new(seq_t, npw);
    A204086_PS = (unsigned char *)calloc(npw, 1);

    for (i = 0; i < A204086_ND; i++) {
        idx_t d = A204086_D[i];
        seq_t x, y, v;
        if (!A204086_rec(0, 0, i, 0, &x)) continue;
        if (!A204086_rec(1, 0, A204086_find(N / d), 1, &y)) continue;
        if (!A204086_cmul(x, y, &v)) continue;
        if (!have || v < best) { best = v; have = true; }
    }

    mem_free(A204086_MV);
    free(A204086_MS);
    mem_free(A204086_PW);
    free(A204086_PS);
    free(A204086_D);
    return best;
}
