/*
 * A086314  Total number of edges in the distinct simple graphs on n nodes.
 * https://oeis.org/A086314
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, changed
 * Formula:   a(n) = A000088(n)*n*(n-1)/4, with A000088(n) = Sum_{partitions L
 *            of n} 2^c(L)/z(L) (Polya/Burnside count of unlabeled graphs; z =
 *            Prod k^m_k*m_k!, c = Sum floor(L_i/2) + Sum_{i<j} gcd(L_i,L_j))
 * Range:     u8 n <= 5, u16 n <= 7, u32 n <= 10, u64 n <= 14, u128 n <= 18,
 *            big any n
 * Validated: partial, pass, 18 terms through n = 18 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static int G_n;
static int G_parts[80];
static int G_fixed;
static seq_t G_acc;
static seq_t G_fact;

static int G_gcd(int a, int b)
{
    while (b) { int t = a % b; a = b; b = t; }
    return a;
}

static int G_v2(int x)
{
    int r = 0;
    while (x > 0 && (x & 1) == 0) { x >>= 1; r++; }
    return r;
}

static int G_odd(int x)
{
    while (x > 0 && (x & 1) == 0) x >>= 1;
    return x;
}

static seq_t G_pow2(int e)
{
    seq_t r = 1;
    int i;
    for (i = 0; i < e; i++) r = r * 2;
    return r;
}

static void G_process(int len)
{
    int i, j;
    int c = 0, a = 0;
    seq_t oddz = 1, fullz = 1;
    for (i = 0; i < len; i++) {
        c += G_parts[i] / 2;
        for (j = i + 1; j < len; j++) c += G_gcd(G_parts[i], G_parts[j]);
    }
    i = 0;
    while (i < len) {
        int k = G_parts[i];
        int m = 0, t;
        while (i < len && G_parts[i] == k) { m++; i++; }
        for (t = 0; t < m; t++) {
            a += G_v2(k);
            oddz = oddz * (seq_t)G_odd(k);
            fullz = fullz * (seq_t)k;
        }
        for (t = 2; t <= m; t++) {
            a += G_v2(t);
            oddz = oddz * (seq_t)G_odd(t);
            fullz = fullz * (seq_t)t;
        }
    }
    if (G_fixed) {
        seq_t x = oddz;
        int it;
        if (c < a) return;
        for (it = 0; it < 9; it++) x = x * ((seq_t)2 - oddz * x);
        G_acc = G_acc + G_pow2(c - a) * x;
    } else {
        G_acc = G_acc + (G_fact / fullz) * G_pow2(c);
    }
}

static void G_rec(int rem, int maxp, int len)
{
    int k;
    if (rem == 0) { G_process(len); return; }
    for (k = (rem < maxp ? rem : maxp); k >= 1; k--) {
        G_parts[len] = k;
        G_rec(rem - k, k, len + 1);
    }
}

seq_t a(idx_t n)
{
    seq_t x = 1, G, h;
    int cnt = 0, i;
    while (x != 0 && cnt < 400) { x <<= 1; cnt++; }
    G_fixed = (cnt < 400);
    G_n = (int)n;
    G_acc = 0;
    G_fact = 1;
    for (i = 2; i <= G_n; i++) G_fact = G_fact * (seq_t)i;
    G_rec(G_n, G_n, 0);
    G = G_fixed ? G_acc : (G_acc / G_fact);
    h = ((seq_t)n * ((seq_t)n - 1)) / 2;
    if ((h & 1) == 0) return G * (h / 2);
    return (G / 2) * h;
}
