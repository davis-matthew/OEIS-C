/*
 * A381697  Zeroless integers of the form 10*k+1 such that the 9 integers
 *          10*k+1..10*k+9 all belong to A381631.
 * https://oeis.org/A381697
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   search. a(n) = 10*k+1, where k is zeroless and 10*k+d is in
 *            A381631 for every d = 1..9. For each digit count L and digit sum
 *            s of k, any prime >= 11 dividing s+d must divide 10*k+d.
 *            Combined by CRT with k == s (mod 9), this fixes k modulo a large
 *            M, so only k == c (mod M) is checked in full
 * Range:     u8 n <= 1, u16 n <= 1, u32 n <= 11, u64 n <= 22, u128 n <= 22,
 *            big any n
 * Validated: partial, pass, 22 terms through n = 22 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdbool.h>

typedef unsigned __int128 A381697_u128;

static A381697_u128 *A381697_terms = NULL;
static size_t A381697_nterms = 0, A381697_cap = 0;
static int A381697_nextL = 0;

static void A381697_push(A381697_u128 k)
{
    if (A381697_nterms == A381697_cap) {
        size_t nc = A381697_cap ? 2 * A381697_cap : 64;
        A381697_u128 *p = (A381697_u128 *)realloc(A381697_terms, nc * sizeof(A381697_u128));
        if (!p) return;
        A381697_terms = p;
        A381697_cap = nc;
    }
    A381697_terms[A381697_nterms++] = k;
}

static int A381697_cmp(const void *x, const void *y)
{
    A381697_u128 u = *(const A381697_u128 *)x, v = *(const A381697_u128 *)y;
    return (u < v) ? -1 : (u > v) ? 1 : 0;
}

/* Full test of k (L digits, required digit sum s). */
static bool A381697_check(A381697_u128 k, int L, int s)
{
    int dig[64];
    int i, d, sum = 0;
    for (i = L - 1; i >= 0; i--) {
        int t = (int)(k % 10);
        if (t == 0) return false;
        dig[i] = t;
        sum += t;
        k /= 10;
    }
    if (sum != s) return false;
    for (d = 1; d <= 9; d++) {
        unsigned S = (unsigned)(s + d);
        unsigned km = 0, pm = 1 % S, x, p;
        for (i = 0; i < L; i++) {
            km = (km * 10u + (unsigned)dig[i]) % S;
            pm = (pm * (unsigned)dig[i]) % S;
        }
        x = (km * 10u + (unsigned)d) % S;
        p = (pm * (unsigned)d) % S;
        if ((x * p) % S != 0) return false;
    }
    return true;
}

static unsigned A381697_inv(unsigned a, unsigned R)
{
    unsigned x;
    a %= R;
    for (x = 1; x < R; x++)
        if ((a * x) % R == 1) return x;
    return 0;
}

static void A381697_process(int L)
{
    size_t start = A381697_nterms;
    A381697_u128 lo = 1, hi;
    int i, s, d;
    if (L == 0) {
        A381697_push(0);
        return;
    }
    for (i = 1; i < L; i++) lo *= 10;
    hi = lo * 10 - 1;
    for (s = L; s <= 9 * L; s++) {
        A381697_u128 M = 9, c = (A381697_u128)(s % 9), k;
        for (d = 1; d <= 9; d++) {
            unsigned R = (unsigned)(s + d), r, t, Mr, cr;
            while (R % 2 == 0) R /= 2;
            while (R % 3 == 0) R /= 3;
            while (R % 5 == 0) R /= 5;
            while (R % 7 == 0) R /= 7;
            if (R <= 1) continue;
            if (M > hi) break;   /* already at most one candidate */
            /* 10k + d == 0 (mod R)  =>  k == -d * 10^{-1} (mod R) */
            r = (R - ((unsigned)d * A381697_inv(10, R)) % R) % R;
            Mr = (unsigned)(M % R);
            cr = (unsigned)(c % R);
            t = (((r + R - cr) % R) * A381697_inv(Mr, R)) % R;
            c = c + M * (A381697_u128)t;
            M *= R;
        }
        k = lo + ((c + M - lo % M) % M);
        for (; k <= hi; k += M) {
            if (A381697_check(k, L, s)) A381697_push(k);
        }
    }
    if (A381697_nterms > start)
        qsort(A381697_terms + start, A381697_nterms - start,
              sizeof(A381697_u128), A381697_cmp);
}

seq_t a(idx_t n)
{
    A381697_u128 v, p = 1;
    seq_t res = 0;
    if (n == 0) return 0;
    while ((idx_t)A381697_nterms < n && A381697_nextL < 36) {
        A381697_process(A381697_nextL);
        A381697_nextL++;
    }
    if ((idx_t)A381697_nterms < n) return 0;
    v = A381697_terms[n - 1] * 10 + 1;
    while (p <= v / 10) p *= 10;
    while (p > 0) {
        res = res * 10 + (seq_t)(int)((v / p) % 10);
        p /= 10;
    }
    return res;
}
