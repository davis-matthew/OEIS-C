/*
 * A324340  a(n) = A046692(A005940(1+n)), where A005940 is the Doudna sequence
 *          and A046692 is the Dirichlet inverse of sigma function.
 * https://oeis.org/A324340
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = A046692(A005940(1+n)); the exponent of prime(k) in
 *            A005940(1+n) is the number of 1's in binary n followed by k-1
 *            zeros, and A046692 is multiplicative with a(p) = -(p+1), a(p^2)
 *            = p, a(p^k) = 0 for k > 2
 * Range:     i8 n <= 40, i16 n <= 1193, i32 n <= 16383, i64 n <= 16383,
 *            i128 n <= 16383, big any n
 * Validated: full, pass, 16384 terms through n = 16383 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

seq_t a(idx_t n)
{
    int cnt[80];
    int primes[80];
    int i, np = 0, c;
    for (i = 0; i < 80; i++) cnt[i] = 0;
    for (c = 2; np < 80; c++) {
        bool ok = true;
        for (int d = 2; d * d <= c; d++)
            if (c % d == 0) { ok = false; break; }
        if (ok) primes[np++] = c;
    }

    idx_t m = n;
    int k = 0;
    while (m > 0) {
        if (m & 1) {
            cnt[k]++;
            m = (m - 1) / 2;
        } else {
            m /= 2;
            k++;
        }
    }

    seq_t res = 1;
    for (i = 0; i <= k && i < 80; i++) {
        if (cnt[i] == 0) continue;
        if (cnt[i] > 2) return 0;
        if (cnt[i] == 1) res *= -((seq_t)primes[i] + 1);
        else res *= (seq_t)primes[i];
    }
    return res;
}
