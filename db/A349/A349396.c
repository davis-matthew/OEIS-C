/*
 * A349396  Dirichlet convolution of A342001 ({arithmetic derivative of
 *          n}/A003557(n)) with A055615 (Dirichlet inverse of n).
 * https://oeis.org/A349396
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = Sum_{d|n} d*mu(d) * A342001(n/d), A342001(m) =
 *            Sum_{p^v||m} v*rad(m)/p
 * Range:     i8 n <= 128, i16 n <= 20000, i32 n <= 20000, i64 n <= 20000,
 *            i128 n <= 20000, big any n
 * Validated: full, pass, 20000 terms through n = 20000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>

seq_t a(idx_t n)
{
    idx_t pr[64];
    int ex[64];
    int k = 0;
    idx_t t = n;
    idx_t p;
    for (p = 2; p <= t / p; p++) {
        if (t % p == 0) {
            int e = 0;
            while (t % p == 0) { t /= p; e++; }
            pr[k] = p; ex[k] = e; k++;
        }
    }
    if (t > 1) { pr[k] = t; ex[k] = 1; k++; }

    seq_t total = 0;
    unsigned long long mask;
    unsigned long long lim = 1ULL << k;
    for (mask = 0; mask < lim; mask++) {
        seq_t d = 1;
        int bits = 0;
        seq_t rad = 1;
        int i;
        for (i = 0; i < k; i++) {
            int f = ex[i];
            if ((mask >> i) & 1ULL) {
                d *= (seq_t)pr[i];
                bits++;
                f--;
            }
            if (f > 0) rad *= (seq_t)pr[i];
        }
        seq_t term = 0;
        for (i = 0; i < k; i++) {
            int f = ex[i] - (int)((mask >> i) & 1ULL);
            if (f > 0) term += (seq_t)f * (rad / (seq_t)pr[i]);
        }
        seq_t c = d * term;
        if (bits & 1) total -= c; else total += c;
    }
    return total;
}
