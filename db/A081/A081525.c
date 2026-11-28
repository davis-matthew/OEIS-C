/*
 * A081525  Erroneous version of A027612.
 * https://oeis.org/A081525
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = A001705(n)/gcd(A001705(n), n!), A001705(n) =
 *            n!*((n+1)*H_n - n); i.e. the numerator of (n+1)*H_n - n in
 *            lowest terms
 * Range:     i8 n <= 4, i16 n <= 8, i32 n <= 11, i64 n <= 11, i128 n <= 11,
 *            big any n
 * Validated: partial, pass, 11 terms through n = 11 (2026-11-21)
 * Helpers:   gcd
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include "../utils/gcd.h"

seq_t a(idx_t n) {
    seq_t P = 0, Q = 1;
    for (idx_t k = 1; k <= n; k++) {
        seq_t kk = (seq_t)k;
        seq_t np = P * kk + Q;
        seq_t nq = Q * kk;
        seq_t g = gcd(np, nq);
        P = np / g;
        Q = nq / g;
    }
    seq_t num = ((seq_t)n + 1) * P - (seq_t)n * Q;
    seq_t g = gcd(num, Q);
    if (g == 0) return num;
    return num / g;
}
