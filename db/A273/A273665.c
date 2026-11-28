/*
 * A273665  a(0) = 0; for n >= 1: if n = A153880(k) for some k, then a(n) =
 *          2*a(k), otherwise, n = A273670(h) for some h, and a(n) = 1 +
 *          2*a(h).
 * https://oeis.org/A273665
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(0)=0; for n>=1, if n has no maximal factorial-base digit (n in
 *            A153880), a(n) = 2*a(k) where A153880(k)=n; otherwise a(n) = 1 +
 *            2*a(h) where A273670(h)=n
 * Range:     u8 n <= 44, u16 n <= 368, u32 n <= 5040, u64 n <= 5040,
 *            u128 n <= 5040, big any n
 * Validated: full, pass, 5041 terms through n = 5040 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>

/* factorial-base digits of n: d[k] for k=1..L, weight k!, 0<=d[k]<=k; returns L */
static int a273665_digits(idx_t n, idx_t *d)
{
    int L = 0;
    idx_t k = 1;
    while (n > 0) {
        d[++L] = n % (k + 1);
        n /= (k + 1);
        ++k;
    }
    return L;
}

static seq_t a273665_rec(idx_t n)
{
    if (n == 0) return (seq_t)0;

    idx_t d[40];
    int L = a273665_digits(n, d);

    bool hasmax = false;
    for (int k = 1; k <= L; ++k)
        if (d[k] == (idx_t)k) { hasmax = true; break; }

    if (!hasmax) {
        /* inverse of shift: digit at weight k! moves to weight (k-1)! */
        idx_t m = 0;
        idx_t fac = 1;              /* (k-1)! */
        for (int k = 2; k <= L; ++k) {
            m += d[k] * fac;
            fac *= (idx_t)k;
        }
        return (seq_t)2 * a273665_rec(m);
    }

    /* count x in [0,n] with no maximal digit */
    idx_t f[40];
    f[0] = 1;
    for (int k = 1; k <= L && k < 21; ++k) f[k] = f[k - 1] * (idx_t)k;
    idx_t cnt = 0;
    bool complete = true;
    for (int k = L; k >= 1; --k) {
        cnt += d[k] * f[k - 1];
        if (d[k] == (idx_t)k) { complete = false; break; }
    }
    if (complete) cnt++;
    /* numbers in [1,n] with a maximal digit, minus one for 0-based index */
    idx_t h = n - (cnt - 1) - 1;
    return (seq_t)1 + (seq_t)2 * a273665_rec(h);
}

seq_t a(idx_t n)
{
    return a273665_rec(n);
}
