/*
 * A115665  Brilliant numbers (A078972) whose digit reversal is a semiprime
 *          (A001358).
 * https://oeis.org/A115665
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = n-th number k that is brilliant (A078972: k=p*q, p,q
 *            prime with equal digit counts) and whose digit reversal is a
 *            semiprime (A001358); found by search with trial division
 * Range:     u8 n <= 7, u16 n <= 49, u32 n <= 49, u64 n <= 49, u128 n <= 49,
 *            big any n
 * Validated: partial, pass, 49 terms through n = 49 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>

static int A115665_ndig(seq_t x)
{
    int c = 0;
    while (x > 0) { c++; x /= 10; }
    return c;
}

/* Returns true if m = p*q with p, q prime (p smallest); sets *p and *q. */
static bool A115665_semiprime(seq_t m, seq_t *p, seq_t *q)
{
    if (m < 4) return false;
    seq_t d = 2;
    while (d * d <= m) {
        if (m % d == 0) break;
        d++;
    }
    if (d * d > m) return false;           /* m is prime */
    seq_t r = m / d;
    for (seq_t e = 2; e * e <= r; e++) {
        if (r % e == 0) return false;
    }
    *p = d;
    *q = r;
    return true;
}

static seq_t A115665_rev(seq_t x)
{
    seq_t r = 0;
    while (x > 0) {
        r = r * 10 + x % 10;
        x /= 10;
    }
    return r;
}

seq_t a(idx_t n)
{
    idx_t found = 0;
    for (seq_t k = 4; ; k++) {
        seq_t p, q, p2, q2;
        if (!A115665_semiprime(k, &p, &q)) continue;
        if (A115665_ndig(p) != A115665_ndig(q)) continue;
        if (!A115665_semiprime(A115665_rev(k), &p2, &q2)) continue;
        found++;
        if (found == n) return k;
    }
}
