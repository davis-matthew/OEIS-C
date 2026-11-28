/*
 * A378600  Signed variant of Zumkeller deficiency: a(n) = signum(A033879(n))
 *          * A103977(n).
 * https://oeis.org/A378600
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = 2n - sigma(n) if that is >= 0, else -A103977(n), the Zumkeller
 *            deficiency min |sum +-d| over the divisors = min |sigma - 2S| over
 *            subset sums S of the divisors (exact bitset DP)
 * Range:     i8 n <= 130, i16 n <= 20000, i32 n <= 20000, i64 n <= 20000,
 *            i128 n <= 20000, big any n
 * Validated: full, pass, 20000 terms through n = 20000 (2026-11-22)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

/* (The old code got the Zumkeller deficiency wrong, e.g. 945 is Zumkeller,
   so a(945) = 0, not -1.) */
seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n, d, sig = 0, s, best;
    unsigned char *R;
    if (m < 1) return (seq_t)0;
    for (d = 1; d <= m; d++) if (m % d == 0) sig += d;
    if (2 * m >= sig) return (seq_t)(2 * m - sig);
    R = (unsigned char *)calloc(sig + 1, 1);
    if (!R) exit(EXIT_FAILURE);
    R[0] = 1;
    for (d = 1; d <= m; d++) {
        if (m % d) continue;
        for (s = sig; s >= d; s--) if (R[s - d]) R[s] = 1;
    }
    best = sig;
    for (s = 0; s <= sig; s++)
        if (R[s]) { uint64_t v = sig > 2 * s ? sig - 2 * s : 2 * s - sig; if (v < best) best = v; }
    free(R);
    return (seq_t)0 - (seq_t)best;
}
