/*
 * A390226  Continued fraction of A365075.
 * https://oeis.org/A390226
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base, cofr
 * Formula:   a(n) = n-th term of the continued fraction [0; a(1), a(2), ...]
 *            of the constant A365075 = 0.5306002..., computed by taking N
 *            decimal digits (k-th digit of the k-th reduced fraction in
 *            Cantor's enumeration), building bounds D/10^N and (D+1)/10^N
 *            with big integers, and running Euclid on both until...
 * Range:     u8 n <= 76, u16 n <= 96, u32 n <= 96, u64 n <= 96, u128 n <= 96,
 *            big any n
 * Validated: partial, pass, 97 terms through n = 96 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

static uint64_t A390226_gcd(uint64_t a, uint64_t b) {
    while (b) { uint64_t r = a % b; a = b; b = r; }
    return a;
}

static size_t A390226_trim(const uint32_t *a, size_t n) {
    while (n && !a[n - 1]) n--;
    return n;
}

static int A390226_cmp(const uint32_t *a, size_t la, const uint32_t *b, size_t lb) {
    if (la != lb) return la < lb ? -1 : 1;
    while (la) {
        la--;
        if (a[la] != b[la]) return a[la] < b[la] ? -1 : 1;
    }
    return 0;
}

static size_t A390226_sub(uint32_t *a, size_t la, const uint32_t *b, size_t lb) {
    int64_t borrow = 0;
    for (size_t i = 0; i < la; i++) {
        int64_t v = (int64_t)a[i] - borrow - (i < lb ? (int64_t)b[i] : 0);
        if (v < 0) { v += ((int64_t)1 << 32); borrow = 1; } else borrow = 0;
        a[i] = (uint32_t)v;
    }
    return A390226_trim(a, la);
}

static size_t A390226_shr1(uint32_t *t, size_t lt) {
    for (size_t i = 0; i < lt; i++) {
        t[i] = (t[i] >> 1) | (i + 1 < lt ? (t[i + 1] << 31) : 0);
    }
    return A390226_trim(t, lt);
}

static size_t A390226_shl1(uint32_t *t, size_t lt) {
    uint32_t carry = 0;
    for (size_t i = 0; i < lt; i++) {
        uint32_t nc = t[i] >> 31;
        t[i] = (t[i] << 1) | carry;
        carry = nc;
    }
    if (carry) { t[lt] = carry; lt++; }
    return lt;
}

/* Returns 1 if terms 0..cnt-1 were produced and the expansion continues after them. */
static int A390226_cf(const uint32_t *num, size_t ln, const uint32_t *den, size_t ld,
                      size_t cnt, seq_t *out) {
    size_t cap = (ln > ld ? ln : ld) + 3;
    uint32_t *bx = (uint32_t *)calloc(cap, sizeof(uint32_t));
    uint32_t *by = (uint32_t *)calloc(cap, sizeof(uint32_t));
    uint32_t *t = (uint32_t *)calloc(cap, sizeof(uint32_t));
    uint32_t *x = bx, *y = by;
    size_t lx = ln, ly = ld;
    int ok = 1;
    for (size_t i = 0; i < ln; i++) x[i] = num[i];
    for (size_t i = 0; i < ld; i++) y[i] = den[i];
    lx = A390226_trim(x, lx);
    ly = A390226_trim(y, ly);
    for (size_t i = 0; i < cnt; i++) {
        if (ly == 0) { ok = 0; break; }
        for (size_t j = 0; j < cap; j++) t[j] = 0;
        for (size_t j = 0; j < ly; j++) t[j] = y[j];
        size_t lt = ly;
        size_t s = 0;
        while (A390226_cmp(t, lt, x, lx) <= 0) { lt = A390226_shl1(t, lt); s++; }
        seq_t q = 0;
        for (size_t j = 0; j < s; j++) {
            lt = A390226_shr1(t, lt);
            q = q * 2;
            if (A390226_cmp(x, lx, t, lt) >= 0) {
                lx = A390226_sub(x, lx, t, lt);
                q = q + 1;
            }
        }
        out[i] = q;
        if (lx == 0) { ok = 0; break; }
        uint32_t *tmp = x; x = y; y = tmp;
        size_t tl = lx; lx = ly; ly = tl;
    }
    free(bx); free(by); free(t);
    return ok;
}

seq_t a(idx_t n) {
    size_t cnt = (size_t)n + 1;
    size_t N = 2 * (size_t)n + 40;
    for (;;) {
        uint8_t *dig = (uint8_t *)malloc(N);
        uint64_t sum = 3, x = 1;
        for (size_t k = 1; k <= N; k++) {
            for (;;) {
                if (x * 2 >= sum) { sum++; x = 1; continue; }
                if (A390226_gcd(x, sum - x) == 1) break;
                x++;
            }
            uint64_t p = x, q = sum - x;
            uint64_t r = p % q;
            for (size_t i = 1; i < k; i++) r = (r * 10) % q;
            dig[k - 1] = (uint8_t)((r * 10) / q);
            x++;
        }
        size_t cap = N / 9 + 4;
        uint32_t *D = (uint32_t *)calloc(cap, sizeof(uint32_t));
        uint32_t *U = (uint32_t *)calloc(cap, sizeof(uint32_t));
        uint32_t *P = (uint32_t *)calloc(cap, sizeof(uint32_t));
        size_t lp = 1, ld = 0;
        P[0] = 1;
        for (size_t k = 0; k < N; k++) {
            uint64_t carry = dig[k];
            for (size_t i = 0; i < ld; i++) {
                uint64_t v = (uint64_t)D[i] * 10 + carry;
                D[i] = (uint32_t)v; carry = v >> 32;
            }
            if (carry) { D[ld++] = (uint32_t)carry; }
            carry = 0;
            for (size_t i = 0; i < lp; i++) {
                uint64_t v = (uint64_t)P[i] * 10 + carry;
                P[i] = (uint32_t)v; carry = v >> 32;
            }
            if (carry) { P[lp++] = (uint32_t)carry; }
        }
        for (size_t i = 0; i < ld; i++) U[i] = D[i];
        size_t lu = ld;
        {
            size_t i = 0;
            for (;;) {
                if (i >= lu) { U[lu++] = 1; break; }
                U[i]++;
                if (U[i] != 0) break;
                i++;
            }
        }
        seq_t *c1 = mem_new(seq_t, cnt);
        seq_t *c2 = mem_new(seq_t, cnt);
        int ok1 = A390226_cf(D, ld, P, lp, cnt, c1);
        int ok2 = A390226_cf(U, lu, P, lp, cnt, c2);
        int good = ok1 && ok2;
        if (good) {
            for (size_t i = 0; i < cnt; i++) if (c1[i] != c2[i]) { good = 0; break; }
        }
        seq_t res = good ? c1[cnt - 1] : 0;
        mem_free(c1); mem_free(c2);
        free(dig); free(D); free(U); free(P);
        if (good) return res;
        N *= 2;
    }
}
