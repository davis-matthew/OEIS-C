/*
 * A014646  Inverse of 637th cyclotomic polynomial.
 * https://oeis.org/A014646
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, easy
 * Formula:   1/Phi_m(x) = -Q(x)/(1-x^m) with Q(x) = (x^m-1)/Phi_m(x) =
 *            Prod_{d|m, d<m} (x^d-1)^(-mu(m/d)), so a(n) = -[x^(n mod m)] Q(x)
 * Range:     i8 n <= 1000, i16 n <= 1000, i32 n <= 1000, i64 n <= 1000,
 *            i128 n <= 1000, big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-25)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* m = 637.  Q(x) = (x^m-1)/Phi_m(x) has degree m - phi(m) < m, so it is
   computed exactly as a power series truncated at x^m: multiply by (x^d-1)
   when mu(m/d) = -1, divide by (x^d-1) when mu(m/d) = +1 (d | m, d < m).
   1/Phi_m(x) = -Q(x) * (1 + x^m + x^(2m) + ...), hence period m. */
#define M 637

static int mu(int k)
{
    int r = 1;
    for (int p = 2; p * p <= k; p++)
        if (k % p == 0) {
            k /= p;
            if (k % p == 0) return 0;
            r = -r;
        }
    return k > 1 ? -r : r;
}

seq_t a(idx_t n)
{
    static int64_t T[M];
    static int ready = 0;
    if (!ready) {
        T[0] = 1;
        for (int d = 1; d < M; d++) {
            if (M % d) continue;
            int u = mu(M / d);
            if (u == -1) {            /* multiply by x^d - 1 */
                for (int i = M - 1; i >= 0; i--)
                    T[i] = (i >= d ? T[i - d] : 0) - T[i];
            } else if (u == 1) {     /* divide by x^d - 1 = -(1 - x^d) */
                for (int i = d; i < M; i++) T[i] += T[i - d];
                for (int i = 0; i < M; i++) T[i] = -T[i];
            }
        }
        ready = 1;
    }
    return (seq_t)(-T[n % M]);
}
