/*
 * A119934  Row sums of triangle A119935 (numerator triangle for certain
 *          rationals).
 * https://oeis.org/A119934
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = sum_{j=1..n} numerator(r(n,j)), where r(n,j) = (1/n) *
 *            sum_{n>=k>=m>=j} 1/(k*m), i.e. the (n,j) entry of the cube of
 *            the matrix A[i,j]=1/i (j<=i), computed with exact reduced
 *            fractions via harmonic numbers
 * Range:     u8 n <= 3, u16 n <= 6, u32 n <= 10, u64 n <= 19, u128 n <= 19,
 *            big any n
 * Validated: partial, pass, 19 terms through n = 19 (2026-11-21)
 * Helpers:   gcd, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/gcd.h"
#include "../utils/mem.h"

typedef struct { seq_t num; seq_t den; } A119934_frac;

static void A119934_reduce(A119934_frac *f) {
    seq_t g = gcd(f->num, f->den);
    if (g > 1) { f->num /= g; f->den /= g; }
}

static A119934_frac A119934_add(A119934_frac a, A119934_frac b) {
    seq_t g = gcd(a.den, b.den);
    A119934_frac o;
    o.num = a.num * (b.den / g) + b.num * (a.den / g);
    o.den = (a.den / g) * b.den;
    A119934_reduce(&o);
    return o;
}

static A119934_frac A119934_sub(A119934_frac a, A119934_frac b) {
    seq_t g = gcd(a.den, b.den);
    A119934_frac o;
    o.num = a.num * (b.den / g) - b.num * (a.den / g);
    o.den = (a.den / g) * b.den;
    A119934_reduce(&o);
    return o;
}

static A119934_frac A119934_mul(A119934_frac a, A119934_frac b) {
    seq_t g1 = gcd(a.num, b.den);
    seq_t g2 = gcd(b.num, a.den);
    if (g1 < 1) g1 = 1;
    if (g2 < 1) g2 = 1;
    A119934_frac o;
    o.num = (a.num / g1) * (b.num / g2);
    o.den = (a.den / g2) * (b.den / g1);
    A119934_reduce(&o);
    return o;
}

seq_t a(idx_t n) {
    if (n == 0) return 0;
    size_t cnt = (size_t)n + 1;
    A119934_frac *H  = mem_new(A119934_frac, cnt);
    A119934_frac *S1 = mem_new(A119934_frac, cnt);
    H[0].num = 0;  H[0].den = 1;
    S1[0].num = 0; S1[0].den = 1;
    for (size_t k = 1; k < cnt; ++k) {
        A119934_frac inv; inv.num = 1; inv.den = (seq_t)k;
        H[k] = A119934_add(H[k-1], inv);
        A119934_frac t = H[k];
        t.den = t.den * (seq_t)k;
        A119934_reduce(&t);
        S1[k] = A119934_add(S1[k-1], t);
    }
    seq_t total = 0;
    size_t i = (size_t)n;
    for (size_t j = 1; j <= i; ++j) {
        A119934_frac dS = A119934_sub(S1[i], S1[j-1]);
        A119934_frac dH = A119934_sub(H[i], H[j-1]);
        A119934_frac p = A119934_mul(H[j-1], dH);
        A119934_frac g = A119934_sub(dS, p);
        seq_t nd = g.den * (seq_t)i;
        seq_t gg = gcd(g.num, nd);
        total += g.num / gg;
    }
    mem_free(H);
    mem_free(S1);
    return total;
}
