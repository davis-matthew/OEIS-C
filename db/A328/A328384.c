/*
 * A328384  If n is of the form p^p, a(n) = 0, otherwise a(n) gives the number
 *          of iterations of x -> A003415(x) needed to reach the first number
 *          different from n which is either a prime, or whose degree
 *          (A051903) differs from the degree of n. If the degree of the final
 *          number is <= that of n, then a(n) = -1...
 * https://oeis.org/A328384
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = 0 if n = p^p; otherwise iterate x -> A003415(x) from n
 *            until reaching a prime or a number whose A051903 degree differs
 *            from n's (0 counts as degree -1). Return +count if the final
 *            degree > deg(n), else -count
 * Range:     i8 n <= 47, i16 n <= 107, i32 n <= 5831, i64 n <= 65537,
 *            i128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

/* Factor x by trial division: derivative, max exponent, primality, and whether x = p^p. */
static void a328384_info(seq_t x, seq_t *der, int *deg, bool *isprime, bool *ppow)
{
    *der = 0; *deg = 0; *isprime = false; *ppow = false;
    if (x <= 1) return;
    seq_t rem = x;
    seq_t d = 0;
    int maxe = 0, nprimes = 0, tot = 0;
    seq_t lastp = 0;
    for (seq_t p = 2; p * p <= rem; p++) {
        int e = 0;
        while (rem % p == 0) { rem /= p; e++; }
        if (e > 0) {
            d += (x / p) * (seq_t)e;
            if (e > maxe) maxe = e;
            nprimes++; tot += e; lastp = p;
        }
    }
    if (rem > 1) {
        d += x / rem;
        if (maxe < 1) maxe = 1;
        nprimes++; tot += 1; lastp = rem;
    }
    *der = d;
    *deg = maxe;
    *isprime = (nprimes == 1 && tot == 1);
    if (nprimes == 1 && tot == maxe && lastp == (seq_t)tot) *ppow = true;
}

seq_t a(idx_t n)
{
    seq_t x = (seq_t)n;
    seq_t der;
    int d0;
    bool pr, pp;
    a328384_info(x, &der, &d0, &pr, &pp);
    if (pp) return 0;
    long long count = 0;
    int deg;
    for (;;) {
        x = der;
        count++;
        if (x == 0) { deg = -1; break; }
        a328384_info(x, &der, &deg, &pr, &pp);
        if (pr || deg != d0) break;
    }
    if (deg > d0) return (seq_t)count;
    return -(seq_t)count;
}
