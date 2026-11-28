/*
 * A059175  For a rational number p/q let f(p/q) = p*q divided by the sum of
 *          digits of p and q; a(n) is obtained by iterating f, starting at
 *          n/1, until an integer is reached, or if no integer is ever reached
 *          then a(n) = 0.
 * https://oeis.org/A059175
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  base, easy, nonn, nice
 * Formula:   not stated
 * Range:     u8 n <= 2, u16 n <= 22, u32 n <= 36, u64 n <= 121,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-22)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

/*  Iterate f(p/q) = p*q / (digitsum(p) + digitsum(q)) from n/1 until the
 *  value is an integer (returned), or 0 if a fraction repeats.
 *
 *  The fixed-width builds iterate in unsigned __int128, so an intermediate
 *  numerator past 2^64 does not spoil a term that fits (a(321) ~ 1.02e19
 *  passes through larger fractions); the big (C++) build iterates in seq_t.
 *  p/q is in lowest terms, so gcd(pq, s) = g1 * gcd(q, s/g1) with
 *  g1 = gcd(p, s): cancelling first, the only product formed is the next
 *  numerator (the old code formed p*q in 128 bits, which overflowed under
 *  big: a(5281) has 37 digits).
 */

#include <stdbool.h>
#include <stdlib.h>

#ifdef __cplusplus
typedef seq_t A059175_w;
#else
typedef unsigned __int128 A059175_w;
#endif

static A059175_w A059175_gcd(A059175_w a, A059175_w b)
{
    while (b != 0) { A059175_w t = a % b; a = b; b = t; }
    return a;
}

static A059175_w A059175_ds(A059175_w v)
{
    A059175_w s = 0;
    while (v > 0) { s += v % 10; v /= 10; }
    return s;
}

#define A059175_MAX_STEPS 20000

seq_t a(idx_t n)
{
    A059175_w p = (A059175_w)n, q = 1;
    A059175_w *sp = (A059175_w *)0, *sq = (A059175_w *)0;
    int len = 0, step, i;
    seq_t r = 0;
#ifdef __cplusplus
    sp = new A059175_w[A059175_MAX_STEPS];
    sq = new A059175_w[A059175_MAX_STEPS];
#else
    sp = (A059175_w *)malloc(A059175_MAX_STEPS * sizeof(A059175_w));
    sq = (A059175_w *)malloc(A059175_MAX_STEPS * sizeof(A059175_w));
    if (!sp || !sq) exit(EXIT_FAILURE);
#endif
    sp[len] = p; sq[len] = q; len++;
    for (step = 0; step < A059175_MAX_STEPS; ++step) {
        A059175_w s = A059175_ds(p) + A059175_ds(q);
        A059175_w g1 = A059175_gcd(p, s), s1 = s / g1, g2 = A059175_gcd(q, s1);
        A059175_w np = (p / g1) * (q / g2), nq = s1 / g2;
        bool cycle = false;
        if (nq == 1) { r = (seq_t)np; break; }
        for (i = 0; i < len; ++i)
            if (sp[i] == np && sq[i] == nq) { cycle = true; break; }
        if (cycle || len == A059175_MAX_STEPS) break;   /* never an integer: 0 */
        sp[len] = np; sq[len] = nq; len++;
        p = np; q = nq;
    }
#ifdef __cplusplus
    delete[] sp;
    delete[] sq;
#else
    free(sp);
    free(sq);
#endif
    return r;
}
